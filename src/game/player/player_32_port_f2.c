/* FILE 2 ONLY | game > player > player_32_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's small pieces of monsters and characters, not yet sorted into their own folders: monsters starting a new
   action with fresh waits, the scissortail's answers to hits and walls, the lion's animation events, the crow's
   take-off, two eased moves along a line, reloading while a button is held, three room jobs (scripted waits and camera
   shots), and finding a person or monster by its number.

   A monster or character runs one action at a time (act[0]: 1 normal moves, 2 attacking or aiming, 3 hurt, 4 dead), a
   step of it (act[1]) and pieces of the step (act[2], act[3]). Frames: the game runs at 30 a second, where gFrameStep
   is 2 (it is 1 only in File 2's COLLECTION, at 60 a second); a count of sixtieths of a second divided by it gives
   frames.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "gamecond.h"
#include "rwork.h"
#include "motionm.h"
#include "thing.h"
#include "job.h"
#include "vu0.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "giant_moth.h"
#include "game_player_types.h"
#include "game_setup.h"
#include "game_enemies_scissortail_decls.h"
#include "game_items_item_actions_decls.h"
#include "player_32_f2_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

void func_00562600(ActorF2 *a);
void func_0056A380(ActorF2 *a);
void Enemy16_SetStepTimer();
void Enemy_RollStepTimer(Actor *a);
void Scissortail_BuildMatrixAndMove(Actor6c *a);
void *func_00634C00(s32 n, s32 a);
void Char_SaveStart(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind);
void Enemy18_SetStepTimer(ActorF2 *a);


void Scissortail_PickNextStep(DrawObjFull *o);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *t, s32 motion);

/* Gives a character's byte unkBCD (what it holds is not known yet). Nothing in the C calls it now; it is kept from an
   earlier match.
   In: a, the character. Out: the byte.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) an inline keeps the original's order of loads.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
static inline s32 RelocKey(ActorD *a) {
    return a->unkBCD;
}
/* The two eased moves below are not built from C yet (NON_MATCHING): the original keeps four addresses in other
   registers; 81 words differ. */
#ifdef NON_MATCHING
#endif
/* Scissortail_ReactToHit below is not built from C yet (NON_MATCHING): the original places its chance numbers
   differently; 54 words differ. */

/* The motion fields of an actor using an item: the event frame and the track flags. */

/* One round into the gun each time the hands' animation comes round (the function is further down). */
void Char_LoadWhileHeld(DrawObjFull *o, ItemSlot *it, u8 nextAct);

/* One round into the gun each time the hands' animation comes round (the function is further down). */
void Char_LoadWhileHeldB(DrawObjFull *o, ItemSlot *it, u8 nextAct);

/* One round into the gun each time the hands' animation comes round (the function is further down). */
void Char_LoadWhileHeldC(DrawObjFull *o, ItemSlot *it, u8 nextAct);

extern void (*D_0074EC50[])(Thing *t);

extern void (*D_0074EC88[])(Thing *);

void Enemy_StepThrown(Thing *t);
void Enemy_StepKnockedBack(Thing *t);
extern void (*jtbl_0074ECB0[])(Thing *);
extern void (*jtbl_0074FFD0[])(Thing *);
void Effect_SpawnForEnemy();
extern void (*jtbl_24A408[2])(Thing *t);
extern void (*jtbl_007501B0[])(Thing *t);
extern void (*jtbl_0074ECD0[])(Thing *t);
extern void (*jtbl_0074FF60[])(Thing *t);
extern void (*jtbl_0074FFB0[])(Thing *t);
extern void (*jtbl_00750140[])(Thing *t);
extern void (*jtbl_00750170[])(Thing *t);

/* An NPC's conversation turn work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void Actor_QueueReaction(Thing *t, s32 code);

void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);

/* Starts a new action and step for the monster of the step table D_00717C20 (its steps are in player_28_f2.c). It keeps
   the old action and step (unkBFC, unkBFD) so it can go back to them later, starts the new one from its first piece,
   sets its waits (func_00562600), and marks message 0x18 to send to the other machines.
   In: a, the monster; act, step: the new action and step. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_005625B0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_00562600(a);
    a->unkC54 = 0x18;
}
#endif

/* Sets a monster's waits when it starts a new step, so it does not move like clockwork: in action 1, step 0 a random
   way (act[3] 0 to 2) and a wait of 300 to 479 60ths of a second (5 to 8 seconds); in action 3, step 0 a random way; in
   action 4, step 0 a wait that depends on the difficulty (Enemy_ScaleDifficultyWait, its row unkC47). Runs from
   func_005625B0 and Enemy_Step.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00562600(ActorF2 *a) {
    a->timer1 = 0; /* no wait unless a case below sets one */
    if (a->act[0] == 1 && a->act[1] == 0) {
        /* A random number from 0 to 2 picks the variant. The wait is 300 to 479 ticks (a tick is a sixtieth of a
           second), divided by the ticks in a frame to make frames. */
        a->act[3] = (u16)random_number(1) % 3;
        a->timer1 = ((u16)random_number(1) % 180 + 300) / gFrameStep;
    } else if (a->act[0] == 3 && a->act[1] == 0) {
        a->act[3] = (u16)random_number(1) % 3;
    } else if (a->act[0] == 4 && a->act[1] == 0) {
        /* unkC47 says which row of difficulty waits this enemy uses */
        a->timer1 = Enemy_ScaleDifficultyWait((Thing *)a, a->unkC47);
    }
}
#endif

/* Starts an animation on all of a monster's animation layers (the parts of the model that animate on their own),
   blended over 10 animation frames, when it is not already playing; else it only moves it on one frame. The steps of
   the D_00717C20 monster (player_28_f2.c) use it.
   In: o, the monster; motion, the animation. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Actor_StartMotionIfNew(DrawObjFull *o, s32 motion) {
    if (o->motionTracks[0].motion != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}
#endif

/* The same as func_005625B0 (start a new action and step, keep the old ones, message 0x18) for the monster whose waits
   come from func_0056A380 (its step func_00569B70 calls it; which monster is not worked out yet).
   In: a, the monster; act, step: the new action and step. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0056A330(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_0056A380(a);
    a->unkC54 = 0x18;
}
#endif

/* A copy of Actor_StartMotionIfNew (start an animation on all layers, blended over 10 animation frames, unless it
   already plays), used by another monster's steps (func_00579C50, func_0057A140; which monster is not worked out yet).
   In: o, the monster; motion, the animation. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0057A6E0(DrawObjFull *o, s32 motion) {
    if (o->motionTracks[0].motion != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}
#endif

/* Online: the water monster's glide (step 7 of its table D_007186E0) to the place and heading another player's machine
   sent for it, over 20 frames (two thirds of a second). It plays animation 1, or 2 when the place is far, and each
   frame moves a twentieth of the way and the turn; then it is put exactly there and takes the action, step and timers
   that machine sent. The player sees it slide smoothly into place.
   In: o, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0058C3C0(DrawObjFull *o) {
    Enemy *e = (Enemy *)o; /* the same enemy, for its slide members */

    o->moveFlags = 5;
    o->extraItems[6] = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        e->slideTime = 0x14;
        e->slideStep[0] /= e->slideTime;
        e->slideStep[1] /= e->slideTime;
        e->slideStep[2] /= e->slideTime;
        e->slideTurn /= e->slideTime;
        if (e->slideRun != 0) {
            Char_StartMotionIfNew(o, 2, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            Char_StartMotionIfNew(o, 1, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_003404F0(o->pos, e->slideStep, o->pos);
        o->rot[1] = o->rot[1] + e->slideTurn;
        if (--e->slideTime <= 0) {
            *(Vec3 *)o->pos = *(Vec3 *)e->slideEnd;
            o->rot[1] = e->slideHeading;
            o->act[0] = e->slideAct[0];
            o->act[1] = e->slideAct[1];
            o->act[2] = e->slideAct[2];
            o->act[3] = e->slideAct[3];
            o->timer0 = e->slideTimer0;
            o->timer1 = e->slideTimer1;
        }
        break;
    }
}
#endif

/* The same as func_005625B0 for the water monster (its waits from Enemy16_SetStepTimer; message 1 marked for
   the other machines). Its step func_0058D080 calls it.
   In: a, the monster; act, step: the new action and step. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0058D5F0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy16_SetStepTimer((Thing *)a);
    a->unkC54 = 1;
}
#endif

/* Starts a new action and step for a monster: it keeps the old action and step so it can go back to them, starts the
   new one from its first piece, sets its random waits for the step (Enemy_RollStepTimer), and marks message 1 to send
   to the other players' machines online. Many monsters' steps call it.
   In: a, the monster; act, step: the new action and step. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Actor_SetAction(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy_RollStepTimer(&a->actor);
    a->unkC54 = 1;
}
#endif

/* Reaction 0x29 in File 2's reaction table (game_extra_tables_f2.c): the character stands (action 1, step 0) and a
   script takes over its controls (status bit 0x1000, unkBE8 set); the other machines are told. A room script hands this
   out when a scene starts (which scenes is not worked out yet).
   In: a, the character. Out: nothing.

   How the games differ: File 1's slot is set_actor_action_one_snapshot (commands.c).

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00601BB0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
    serialize_actor_state_message_candidate(a, 1);
}
#endif

/* The scissortail's hurt step 1 (in both games' step tables): when a hit lands it plays its recoil (animation 0x20)
   and, when that ends, picks what to do next by its health (Scissortail_PickNextStep). Runs once a frame while the step
   lasts.
   In: o, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x20);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Scissortail_PickNextStep(o);
        }
        break;
    }
}
#endif
/* Scissortail_ReactToHit below is not built from C yet (NON_MATCHING): the original places its chance numbers
   differently; 54 words differ. */

/* The chance in per cent, by how much health is left: 4, 8, 20 or 80.
   File 2 only. */
static inline u16 Health_GetReactChance(f32 ratio) {
    if (ratio >= D_00239D80) {
        return 4;
    }
    if (ratio >= D_2492C8) {
        return 8;
    }
    if (ratio >= D_00239D7C) {
        return 20;
    }
    return 80;
}

/* What the scissortail does after a hit (Scissortail_PickNextStep and func_0062D0A0 hand over to it). When unkC56 bit 1
   is set and the top byte of its flag word is 0 (what these two mark is not known yet), it takes a chance by how much
   health it has left: 4, 8, 20 or 80 in 100, more the weaker it is. On a hit of the chance, the machine that runs the
   room starts action 1, step 9 (from piece 2 when it is in animation 0x1E or 0x1F); any other machine starts action 1,
   step 4. Otherwise it picks what to do about its target (select_actor_target_response_then_adjust_approach_turn_and_restore_phase).
   In: a, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Scissortail_ReactToHit(ActorD *a) {
    f32 ratio;
    u16 chance;
    u8 owner;

    if ((a->unkC56 & 1) && a->unkBB8.byte[3] == 0) {
        ratio = (f32)a->hp / (f32)a->maxHp;
        chance = Health_GetReactChance(ratio);
        if (random_number(1) % 100 < chance) {
            owner = gGamePlayerNo[0];
            if (owner == get_first_room_owner(a->room)) {
                Scissortail_SetAction((Enemy *)a, 1, 9);
                if (a->motion == 0x1E || a->motion == 0x1F) {
                    a->act[2] = 2;
                }
            } else {
                Scissortail_SetAction((Enemy *)a, 1, 4);
            }
            return;
        }
    }
    select_actor_target_response_then_adjust_approach_turn_and_restore_phase((Enemy *)a);
}

/* While the scissortail clings to a wall or ceiling (Scissortail_FollowSurfaceEdge), looks to one side of it for an
   edge: a quarter turn left (side 0) or right of the way it faces (yaw), as far as D_006DE7B0 scaled by its size. When
   something is there it turns away (action 1, step 3, with the other side as its way; or step 8 in steps 4 to 8).
   In: a, the scissortail; yaw, the way it faces (0x10000 a full turn); side, 0 left or 1 right. Out: 1 when it found
   something, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 probe_sideways_and_turn(ActorD *a, s16 yaw, s8 side) {
    s32 kind;
    Vec3 to = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s32 angle;

    Vec3_Scale(&to.x, &to.x, a->unkBC);
    if (side == 0) {
        angle = (s16)(yaw + 0x4000);
    } else {
        angle = (s16)(yaw - 0x4000);
    }
    flvecRotY(&to.x, D_24928C * (s32)(u16)(s16)angle / 65536.0f);
    func_003404F0(&to.x, &to.x, a->pos);
    if (Grid_ShortenSegment(a->pos, &to.x, hit,
            normal, 0x20FFFF, 0, &kind) != 0) {
        if (a->act[1] >= 4 && a->act[1] < 9) {
            Scissortail_SetAction((Enemy *)a, 1, 8);
        } else {
            Scissortail_SetAction((Enemy *)a, 1, 3);
            a->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}
#endif

/* The scissortail's tilt to the wall or ceiling it clings to, once a frame (Enemy_ApplyTiltAndMoveByType). In action 1,
   step 0xB it first keeps this frame's place as last frame's (so it does not move); then it builds its tilt (a
   quaternion, four numbers for a turn, at 0xD30) from the surface's up direction (unkD18) and builds its place-and-turn
   table (matrix) and moves (Scissortail_BuildMatrixAndMove).
   In: a, the scissortail. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00630E60(Actor6c *a) {
    if (a->act[0] == 1 && a->act[1] == 0xB) {
        a->pos80[0] = a->pos[0];
        a->pos80[1] = a->pos[1];
        a->pos80[2] = a->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((f32 *)a->unkD30, (f32 *)a->unkD18, a->unkBBB);
    Scissortail_BuildMatrixAndMove(a);
}
#endif

/* Puts a monster in action 1, step 0xC from its first piece. It is entry 0x24 of gEnemySlideStarts, the table of what a
   monster does after a glide (enemy_handlers_f2.c).
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00630FE0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xC;
    a->act[2] = 0;
    a->act[3] = 0;
}
#endif

/* Notes a hit on this machine's own player, from Char_TakePendingHit. With a weapon of gWeapons kind 8 (what that kind
   is is not worked out yet) in hand it counts unkFCA up (to 255 at most); otherwise it keeps the item in hand (unkC8C)
   in unkC8F, sets bit 0x20 of unkD96 and keeps its player number in unkDA6. What reads these is not worked out yet; the
   aiming and firing steps also call it.
   In: a, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00631C50(ActorD *a) {
    if (a->type == ACTOR_TYPE_PLAYER && a->kind == gGamePlayerNo[0]) {
        if (gWeapons[a->unkCB8].flags & 8) {
            if (a->unkFCA < 0xFF) {
                a->unkFCA++;
            }
            return;
        }
        a->unkC8F = a->unkC8C;
        a->unkD96 |= 0x20;
        a->unkDA6 = a->kind;
    }
}
#endif

/* Answers 1 when a poisoned character (status value 2, "poisoned") gives off its poison bubbles now
   (Effect_SpawnUnderOwnerPeriodically asks): not while flag 0x10000 is set (what it marks is not known yet), and only
   while it walks, runs, backs away or turns (motion kinds 1, 2, 3, 7, 0x22 to 0x24, 0x2E, 0x2F, or 0x1A outside step
   0x34) or aims (action 2, step 0x32).
   In: a, the character. Out: 1 or 0.
   Code note: case 0x1A runs on into the list.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_00633B30(ActorD *a) {
    if (!(a->unkBB8.word & 2)) {
        return 0;
    }
    if (a->unkBBC.word & 0x10000) {
        return 0;
    }
    switch (a->motionKind) {
    case 0x1A:
        if (a->act[1] == 0x34) {
            break;
        }
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    if (a->act[0] == 2 && a->act[1] == 0x32) {
        return 1;
    }
    return 0;
}
#endif

/* Stops a character's head look, so its head turns back to the front: its look mode, turn, angles, what it looks at and
   the wait before the next look are all cleared. Char_UpdateHeadLook calls it when the look ends.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_ResetHeadLook(DrawObjFull *o) {
    o->headAngle[1] = 0;
    o->headAngle[0] = 0;
    o->lookStep[1] = 0;
    o->lookStep[0] = 0;
    o->lookMode = 0;
    o->lookTime = 0;
    o->lookWait = 0;
    o->lookAt = NULL;
}
#endif

/* Answers 1 while a character aims its gun: action 2 at step 1 or 0x32, or step 2 with a weapon of gWeapons kind 8
   (what that kind is is not worked out yet). The online update (send_char_update.c) asks it.
   In: a, the character. Out: 1 or 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 Char_IsAiming(ActorD *a) {
    if (a->act[0] != 2) {
        return 0;
    }
    switch (a->act[1]) {
    case 1:
    case 0x32:
        return 1;
    case 2:
        if (gWeapons[a->unkCB8].flags & 8) {
            return 1;
        }
        break;
    }
    return 0;
}
#endif
/* The two eased moves below are not built from C yet (NON_MATCHING): the original keeps four addresses in other
   registers; 81 words differ. */
#ifdef NON_MATCHING

/* Gives the point a fraction x / y of the way from from to to, eased so the move starts and ends gently. Many
   held-and-carried steps use it to move a character into place over a few frames (a door align, a walk to a spot).
   In: out, the point to fill; from, to: the two points; x, y: the fraction (y 0 gives the end). Out: nothing.
   Name: worked out from what it does.
   Code note: not yet built from this C (NON_MATCHING): the original keeps four addresses in other registers, and the
   build is 81 words off.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif

/* The same as interpolate_position_smooth, eased so the move starts slowly and ends fast. Char_HeldAndTakenAway uses
   it.
   In: out, the point to fill; from, to: the two points; x, y: the fraction. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Vec3_BlendSpeedingUp(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif
#endif

/* Clears a character's status bit 0x08000000 after a hit (Char_TakePendingHit). What the bit marks is not worked out
   yet.
   In: a, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0063A420(ActorF2 *a) {
    a->unkBB8 &= ~0x08000000;
}
#endif

/* Clears a player's count at 0xD28 (unkD28) after a hit (Char_TakePendingHit). What it counts is not worked out yet.
   In: p, the character (only a player is changed). Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0063AAE0(DrawObjFull *p) {
    if (p != NULL && p->type == ACTOR_TYPE_PLAYER) {
        p->unkD28 = 0;
    }
}
#endif

/* Finds a person or monster by the number online messages and aiming use: 0xFF none; 0x80 to 0x87 the players; 0x88 and
   up the computer characters (func_00634C00); below 0x80 the monster of that enemy group. The aiming code uses
   it.
   In: id, the number. Out: the person or monster, or NULL.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void *Actor_FindByNumber(u8 id) {
    u32 n;
    u8 obj;

    if (id == 0xFF) {
        return NULL;
    }
    n = id & 0x7F;
    if (id & 0x80) {
        if (n < 8) {
            return &gPlayers[n];
        }
        return func_00634C00(n - 8, 0xFF);
    }
    obj = gEnemySets[n].obj;
    if (obj == 0xFF) {
        return NULL;
    }
    return gEnemyPool[obj];
}
#endif

/* One frame of a character pushing rounds into its gun one at a time, while the player holds the use-item button (File
   2's copy of File 1's advance_item_use_motion_b). The player sees a round go in each time the hands' animation comes
   round. When the animation passes the frame where the round goes in, one round goes in (Char_UseItem; answer 3: no
   more can go in). When the animation has played out, it moves on to part nextAct if the gun is full, no more can go
   in, or this machine's player has let go of the use-item button. Nothing names it in the C yet.
   In: o, the character; it, the gun's place in the room's items; nextAct, the part that comes next. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the early return keeps the jump into this arm as
   the original has it.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_LoadWhileHeld(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* match: the early return keeps the jump into this arm as the original has it. */
            return;
        }
    }
}
#endif

/* A second copy of Char_LoadWhileHeld (one round in each time the hands' animation comes round, while the use-item
   button is held), for another loading style; which guns use it is not worked out yet.
   In: o, the character; it, the gun's place; nextAct, the next part. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the early return keeps the jump into this arm as
   the original has it.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_LoadWhileHeldB(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* match: the early return keeps the jump into this arm as the original has it. */
            return;
        }
    }
}
#endif

/* A third copy of Char_LoadWhileHeld, for a third loading style; which guns use it is not worked out yet.
   In: o, the character; it, the gun's place; nextAct, the next part. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the early return keeps the jump into this arm as
   the original has it.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_LoadWhileHeldC(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->motionSpeed);
    if (v->trackFlags & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGamePlayerNo[0] && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* match: the early return keeps the jump into this arm as the original has it. */
            return;
        }
    }
}
#endif

/* Entry 1 of enemy type 63's action table (D_00720090; type 63 is the hidden companion of type 64): it stays hidden and
   sets unkC9E (what that does is not known yet).
   In: a, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006538F0(ActorF2 *a) {
    a->visible = 0;
    a->unkC9E = 1;
}
#endif

/* Entry 3 of the same table D_00720090: the same as func_006538F0 (hidden, unkC9E set).
   In: a, the enemy. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00653E60(ActorF2 *a) {
    a->visible = 0;
    a->unkC9E = 1;
}
#endif

/* Starts a new action and step for a monster: it keeps the old action and step, starts the new one from its first
   piece, sets the waits that go with it (Enemy18_SetStepTimer), and marks message 1 to send to the other
   players' machines. Many monsters' steps call it.
   In: a, the monster; act, step: the new action and step. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy18_SetStepTimer(a);
    a->unkC54 = 1;
}
#endif

/* Puts a monster in action 1, step 0xE from its first piece: entries 0x12 and 0x40 of gEnemySlideStarts, the table of
   what a monster does after a glide (enemy_handlers_f2.c).
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0065B640(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xE;
    a->act[2] = 0;
    a->act[3] = 0;
}
#endif

/* Sets the two colours of a monster model's first material as it is drawn (Actor_DrawByKindF2): for a monster of def 0
   with unk4 1, the colours in D_007202E0 and D_007202F0; any other gets grey (one tenth and nine tenths of full),
   keeping its see-through amount. Which monster this is is not worked out yet.
   In: obj, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void f2_func_0065B660(void *obj) {
    ActorF2 *a = obj;
    Material *mat = &gMaterials[((Slot1468 *)a->model)->ids[0]];

    if (a->def == 0 && a->unk4 == 1) {
        ThingVec4 col = D_007202F0;
        *(ThingVec4 *)mat->col1 = D_007202E0;
        *(ThingVec4 *)mat->col2 = col;
        return;
    }
    mat->col1[0] = mat->col1[1] = mat->col1[2] = D_00239CD0;
    mat->col2[0] = mat->col2[1] = mat->col2[2] = D_249148;
}
#endif

/* Online: keeps the host's answer to player n's request to pick something up (serverAnswer, at 0xB4C) and which request
   it answers (serverAnswerTo, 0xB4D), in session sub-modes 1 and 2. The pick-up code then reads it. Nothing names this
   function in the C yet.
   In: n, the player (counted from 1); answer; request. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_0065F590(s32 n, s8 answer, s8 request) {
    DrawObjFull *p;

    if (is_session_submode_1_or_2() != 0) {
        p = &gPlayers[n - 1];
        p->serverAnswer = answer;
        p->serverAnswerTo = request;
    }
}
#endif

/* Clears the online claims when a session starts (Game_InitSession). A claim is a lock that lets only one player at a
   time use a thing (a door, a choice). It clears who holds each claim (0xFF none), the time left, the counts, and a
   fourth table (D_0048AE50, set to -1; what it holds is not worked out yet).

   How the games differ: File 1's initialize_claim_owner_arrays also clears the pending commands.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Claim_ClearOwners(void) {
    memset(D_0048AC10.claimHolder, 0xFF, sizeof(D_0048AC10.claimHolder));
    memset(gClaimTimes, 0, sizeof(gClaimTimes));
    memset(gClaimCounts, 0, sizeof(gClaimCounts));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
}
#endif

/* The lion's animation events (enemy kind 0x21, the lion in Wild Things): as each of its animations passes set frames,
   it plays footsteps, roars and other sounds, and starts its attacks (crossing_gated_collision_flag_and_descriptor_update_candidate; some attacks depend on
   its variant). Speed is how far the animation moved this frame. Runs once a frame while it is in our room.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void MotionEvents_00697BA0(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x22, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x44, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xBC, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x134, t, 0xB, 1, speed);
        break;
    case 0x65:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x22, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x44, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(0x104, t, 0xA, 0, speed);
        break;
    case 0x6E:
        Enemy_PlayVariedSoundAtFrame(0x2C, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x64, t, 0, 1, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 9, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x88, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xB2, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xC8, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xDE, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x118, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x13A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x14A, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x166, t, 0, 1, speed);
        break;
    case 0x6F:
        Enemy_PlayVariedSoundAtFrame(0x14, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x14, t, 0xD, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed);
        break;
    case 0x70:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        break;
    case 0x78:
    case 0x79:
        Enemy_PlayVariedSoundAtFrame(0x1A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x38, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x3C, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x6E, t, 0, 1, speed);
        break;
    case 0x7C:
    case 0x7D:
        Enemy_PlayVariedSoundAtFrame(2, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0, 1, speed);
        /* falls through into the events of motion 0x7E */
    case 0x7E:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 3, 0, speed);
        break;
    case 0x82:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        break;
    case 0x83:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        break;
    case 0xC8:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, (u8)(t->def + 0x8B), speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0xF, 0, speed);
        break;
    case 0xCD:
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, (u8)(t->def + 0x95), speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0xF, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x22, t, 9, 0, speed);
        break;
    case 0xCA:
        if (t->def == 0) {
            if (t->unk9 == 3) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8E, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8D, speed);
            }
        } else {
            if (t->unk9 == 3) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x90, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8F, speed);
            }
        }
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        break;
    case 0x84:
    case 0xCB:
        Enemy_PlaySoundAtFrame(2, t, 2, 0, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0x2C, t, 0x12, 0, speed);
        break;
    case 0xCF:
        if (t->def == 0) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC2, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC3, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC4, speed);
        }
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 0xF, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
        break;
    case 0xD0:
        if (t->def == 0) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC2, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC3, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC4, speed);
        }
        Enemy_PlaySoundAtFrame(2, t, 9, 0, speed);
        Enemy_PlaySoundAtFrame(2, t, 0xF, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
        break;
    case 0xCC:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x97, speed);
        Enemy_PlayVariedSoundAtFrame(6, t, 9, 1, speed);
        Enemy_PlaySoundAtFrame(8, t, 3, 0, speed);
        /* falls through into the next motion's events */
    case 0x12C:
        if (t->unk8 != 4) {
            Enemy_PlayVariedSoundAtFrame(6, t, 5, 1, speed);
        }
        Enemy_PlaySoundAtFrame(0x4E, t, 4, 0, speed);
        break;
    case 0x12E:
        Enemy_PlayVariedSoundAtFrame(0xC, t, 0xB, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x5A, t, 9, 1, speed);
        break;
    case 0x130:
        if (t->unk8 == 4) {
            Enemy_PlaySoundAtFrame(0x10, t, 7, 0, speed);
        } else {
            Enemy_PlayVariedSoundAtFrame(0x10, t, 5, 1, speed);
        }
        Enemy_PlaySoundAtFrame(0xBA, t, 4, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x62, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x86, t, 0, 1, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x1A, t, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x94, t, 4, 0, speed);
        break;
    }
}
#endif

/* A crow's action, once a frame: it counts how often it came near each player (Enemy_UpdatePlayerInterest, which its
   target choice uses), then runs its current step from the crow's table D_0074EC50.
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F3020(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xa);
    D_0074EC50[t->act[1]](t);
}
#endif

/* A crow's action, once a frame: it runs its current step from D_0074EC88 only while it has a target.
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F4D00(Thing *t) {
    if (t->target != NULL) {
        D_0074EC88[t->act[1]](t);
    }
}
#endif

/* The crow's take-off (step 0xE of its table D_0074EC50), once a frame, by piece: 0 the start (func_006F4DE0), 1 the
   climb (func_006F4E50), 2 and 3 the next two parts (Enemy_StartDiveAtTarget, Enemy_CheckDiveEnd; not named yet), 4
   its flight by its
   speed, tipping forward (Enemy_StepThrown), 5 its flight on until it turns round and goes on its way
   (Enemy_StepKnockedBack). The player sees the crow lift off and fly.
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F4D40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        Enemy_StartDiveAtTarget(t);
        break;
    case 3:
        Enemy_CheckDiveEnd(t);
        break;
    case 4:
        Enemy_StepThrown(t);
        break;
    case 5:
        Enemy_StepKnockedBack(t);
        break;
    }
}
#endif

/* The crow's step 0xF: the same take-off pieces as func_006F4D40 (step 0xE). The two steps are the same code; which way
   of taking off each is for is not worked out yet.
   In: t, the crow. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F5500(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        Enemy_StartDiveAtTarget(t);
        break;
    case 3:
        Enemy_CheckDiveEnd(t);
        break;
    case 4:
        Enemy_StepThrown(t);
        break;
    case 5:
        Enemy_StepKnockedBack(t);
        break;
    }
}
#endif

/* A monster's action, once a frame: it marks its enemy group as hurt (gEnemySets flag 0x10) and runs its current step
   from jtbl_0074ECB0 (the crow's fall is step 6 of it).
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F5A10(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_0074ECB0[t->act[1]](t);
}
#endif

/* A falling monster lands: once its fall is under way (timer0 set) and it has come down to its landing height (0xD40),
   its landing runs (Effect_SpawnForEnemy) and the timer is cleared. Nothing names this function in the C yet.
   In: t, the monster. Out: nothing.
   Code note: match: (kept this way to rebuild the original exactly) the height is read through a field at a fixed place
   so the store does not share its base.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F64C0(Thing *t) {
    /* landed: run the landing once */
    if (t->timer0 != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        Effect_SpawnForEnemy(t, 0);
        t->timer0 = 0;
    }
}
#endif

/* A monster's action while it cannot be hit, once a frame: nothing can hit it (move flag 4, no-hit timer held at 255)
   and players' and partners' aim skips it (enemyFlags 0x201); then its current step runs from jtbl_24A408. Nothing
   names this function in the C yet.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F6510(Thing *t) {
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    jtbl_24A408[t->act[1]](t);
}
#endif

/* A monster's action, once a frame: it runs its current step from jtbl_0074ECD0 (func_006F6850 is steps 0 and 1).
   Nothing names this function in the C yet.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F6830(Thing *t) {
    jtbl_0074ECD0[t->act[1]](t);
}
#endif

/* Step 3 of jtbl_0074ECD0: the monster is hidden and out of play (walls do not stop it, it is not put on the floor,
   nothing can hit it, no one aims at it). Its own hidden step and its group's (gEnemySets hiddenStep) are set to 3 so
   others know where it is.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F6B80(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x209;
    FIELD(t, u8, 0xC48) = 3;
    gEnemySets[t->set].hiddenStep = 3;
}
#endif

/* Sends a monster that has a target after it (action 1, step 7), when its wait to attack (timer3) is set or its
   interest in that person is 250 or more (interest is a score the monster builds up by seeing a person); else it goes
   on idling (Enemy_PickNextIdleStep). It keeps its old action, sets the step's timer and tells the other machines. The
   idle steps of several monsters (the crow among them) call it.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Enemy_GoAfterTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->timer3 == 0 && t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        Enemy_PickNextIdleStep(t);
        return;
    }
    t->nextStep = 7;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[3] = 0;
    t->act[2] = 0;
    Enemy_InitStepTimer(t);
    t->tellOthers = 1;
}
#endif

/* Puts a hit monster in action 3 (hurt): step 7 while it is off the floor (noFloor, as in flight), else step 6. Nothing
   names this function in the C yet.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006F74C0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->noFloor != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}
#endif

/* Stores x, y and z in a point (three numbers).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Vec3_Set(f32 *p, f32 x, f32 y, f32 z) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
}
#endif

/* Entry 0 of the room-job table D_006D5E70: the job's thing becomes kind 3 with variant 0 and number 0 (unk4 1), and
   the character given (other) gets reaction 5 (a script holds its controls). What kind 3 is in the game is not worked
   out yet.
   In: t, the job's thing; other, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006FC0C0(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    Actor_QueueReaction(other, 5);
}
#endif

/* Entry 1 of the room-job table D_006D5E70, once: for job argument 0x1D or 0x1E it gives the character a spot to walk
   to (4550, 0, 7740 facing half a turn, or 4550, 0, 7550 facing 0; game units), a walk-on of 170 game units, and
   reaction 0x18 (walk there). It is File 2's twin of File 1's Job_InitFourTargetPoses, with two spots instead of four.
   In: j, the job; o, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006FC0F0(Job *j, Thing *o) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        if (j->args[0] == 0x1D) {
            o->standPos[0] = 4550;
            o->standPos[1] = 0;
            o->standPos[2] = 7740;
            o->standHeading = 0x8000;
            o->walkOn = 170.0f;
            Actor_QueueReaction(o, 0x18);
        }
        if (j->args[0] == 0x1E) {
            o->standPos[0] = 4550;
            o->standPos[1] = 0;
            o->standPos[2] = 7550;
            o->standHeading = 0;
            o->walkOn = 170.0f;
            Actor_QueueReaction(o, 0x18);
        }
    }
}
#endif

/* Entry 0 of the room-job table D_0074FDA0: it clears the byte D_00491192, waits until every bit of args[0] is set in
   it, then raises event flag args[1] as ours (EvFlag_PutAsOurs) and ends. What sets the bits (a puzzle's parts, as a
   guess) is not worked out yet.
   In: j, the job. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Job_WaitForBitsSetFlag(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        D_00491192[0] = 0;
        j->step++;
    case 1:
        if (args[0] == (D_00491192[0] & (u8)args[0])) {
            EvFlag_PutAsOurs(args[1], 1);
            Job_Clear(j);
        }
        break;
    }
}
#endif

/* Entry 2 of the room-job table D_0074FDA0: a camera shot. It shows room camera args[0] for args[1] frames (30 a
   second) while our player is held (reaction 5) and the status screen is closed, then gives the camera and the player
   back (reaction 0). The player sees the view cut away for a moment.
   In: j, the job. Out: nothing.
   Code note: step 0 runs on into step 1.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006FD540(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        j->unkC = args[1];
        Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 5);
        publish_selected_notification_ID_duration_and_active_record_candidate((u8)args[0], 0xFFFE);
        close_status_menu();
        j->step++;
    case 1:
        if (--j->unkC <= 0) {
            RoomCamera_ReleaseForced();
            Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}
#endif

/* Entry 3 of the room-job table D_0074FDA0: as func_006FD540 (room camera args[0] for args[1] frames, the player held),
   but at the end it raises event flag args[2] as ours and keeps the camera.
   In: j, the job. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006FD630(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        j->unkC = args[1];
        Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 5);
        publish_selected_notification_ID_duration_and_active_record_candidate((u8)args[0], 0xFFFE);
        close_status_menu();
        j->step++;
    case 1:
        if (--j->unkC <= 0) {
            EvFlag_PutAsOurs(args[2], 1);
            Actor_QueueReaction((Thing *)&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}
#endif

/* Entry 1 of the action table D_0074FF30 (the monster that walks between rooms): runs its current step from
   jtbl_0074FF60, once a frame.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006FE890(Thing *t) {
    jtbl_0074FF60[t->act[1]](t);
}
#endif

/* Works out how a monster turns to face a point: the nearer way round, at frames turn units (0x10000 a full turn) a
   60th of a second (times gFrameStep a frame), and timer0 gets how many frames the turn takes.
   In: t, the monster; target, the point; frames, the turn speed. Out: nothing.
   @bug: for a turn the other way (more than half a turn round) the time is worked out from diff - 0x8000, not the true
   0x10000 - diff, so the turn time is wrong (a small turn that way runs too long).

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_006FF600(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)func_00346C50(t->pos, (f32 *)&v);
    cur = (u16)t->rot[1];
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * gFrameStep;
        t->turnStep = -speed;
        t->timer0 = (diff - 0x8000) / speed;
    } else {
        speed = frames * gFrameStep;
        t->turnStep = speed;
        t->timer0 = diff / speed;
    }
}
#endif

/* Entry 7 of the action table D_0074FF30 (the monster that walks between rooms): runs its current step from
   jtbl_0074FFB0 (its door steps), once a frame.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00700190(Thing *t) {
    jtbl_0074FFB0[t->act[1]](t);
}
#endif

/* Entry 3 of the action table D_0074FF30: once a frame it marks the monster's enemy group as hurt (gEnemySets flag
   0x10) and runs its current step from jtbl_0074FFD0.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00701A70(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_0074FFD0[t->act[1]](t);
}
#endif

/* An NPC's job while it waits in a conversation (func_00703560, NPC state 7): its turn in the room's talk
   (tick_actor_related_record_retry_sequence_candidate).
   In: n, the NPC. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00703720(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}
#endif

/* Does nothing; func_00703560 calls it for one NPC state.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00703730(void) {
}
#endif

/* Entry 1 of the action table D_00750110 (the second monster that walks between rooms): runs its current step from
   jtbl_00750140, once a frame.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_007046C0(Thing *t) {
    jtbl_00750140[t->act[1]](t);
}
#endif

/* Entry 2 of the action table D_00750110: runs its current step from jtbl_00750170, once a frame.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00705060(Thing *t) {
    jtbl_00750170[t->act[1]](t);
}
#endif

/* A copy of func_006FF600 (how a monster turns to face a point, and how many frames it takes) for the monster of
   D_00750110. Nothing names it in the C yet.
   In: t, the monster; target, the point; frames, the turn speed. Out: nothing.
   @bug: as in func_006FF600, a turn the other way gets its time from diff - 0x8000, not 0x10000 - diff.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00705530(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)func_00346C50(t->pos, (f32 *)&v);
    cur = (u16)t->rot[1];
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * gFrameStep;
        t->turnStep = -speed;
        t->timer0 = (diff - 0x8000) / speed;
    } else {
        speed = frames * gFrameStep;
        t->turnStep = speed;
        t->timer0 = diff / speed;
    }
}
#endif

/* A monster leaving by a door (Enemy_LeaveByDoorB): its group moves on along its route (advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate),
   it looks up the door's route point (the answer is not used), and its group's entry moves to the room behind the door
   and the other machines are told (EnemySet_MoveThroughLinkAndTell, event 0x23, with a random 0 to 7).
   In: t, the monster; a, the route node; b, the door link. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00707740(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&gEnemySets[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&gEnemySets[t->set], seq);
    }
    Enemy_PickRoutePoint(&pt, a, (s8)t->room);
    EnemySet_MoveThroughLinkAndTell(t, b, 0x23,
        (s16)(random_number(1) & 7));
}
#endif

/* Entry 3 of the action table D_00750110: once a frame it marks the monster's enemy group as hurt (gEnemySets flag
   0x10), clears its "told the others" byte and runs its current step from jtbl_007501B0.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void func_00707EC0(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    t->toldOthers = 0;
    jtbl_007501B0[t->act[1]](t);
}
#endif

/* Says whether an online glide may start for a monster (func_00708C60 asks): 1 when the action the other machine sent
   (slideAct[0]) is 1 (moving about), 5 or 6. The two branches on def test the same.
   In: t, the monster. Out: 1 or 0.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 func_00708D00(Thing *t) {
    u8 act = t->slideAct[0];

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}
#endif
