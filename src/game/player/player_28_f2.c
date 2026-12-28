/* FILE 2 ONLY | game > player > player_28_f2.c */
/* Player. */

#include "common.h"
#include "enemy_motion.h"
#include "thing.h"
#include "object.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "model.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "vu0.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "rwork.h"
#include "savedtarget.h"

extern EnemySet gEnemySets[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Actor_ChangeMotionSlow(Thing *t, s32 motion, f32 start);
void func_005D8CF0(Thing *t);
void func_005628D0(Thing *t, s32 motion);
void func_005625B0(Thing *t, s32 a, s32 b);
void func_0057A6E0(Thing *t, s32 motion);
void f2_func_0057A480(Thing *t, s32 a, s32 b);
void Actor_ChangeMotion(Thing *t, s32 motion, f32 start);
void hand_actor_over_to_target(Thing *t);
void Enemy_ChangeAction();

extern void (*D_00717E68[])(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);
void func_0057A790(Thing *t, s32 a);
void func_00709C60(Thing *t, s32 a, f32 x);
void func_00709E40(Thing *t, f32 x);
extern u32 gEventFlags[];        /* the event flags */
void func_0056A560(Thing *t, s32 id);
void func_0056A5D0(Thing *t, s32 a, f32 x, f32 y);
void func_0056A330(Thing *t, s32 a, s32 b);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void func_006F21E0(Thing *t, s32 a);
void func_005B29C0(Thing *t, s32 a);

void EvFlag_PutAsOurs(s32 id, s32 on);
void Actor_SetAction();
void Enemy_EnterActionStep(Thing *t, s32 act, s32 step);
s32 func_0057E600(Thing *t);
void Enemy_SetFullColour();
void func_006F7500(Thing *t, s32 motion, f32 start);
extern u32 D_0048FFF4[];
extern u8 gFrameStep;

/* A motion bank of a thing: its second byte is how many layers it drives. */
typedef struct {
    u8 pad0;
    u8 layers;          /* 0x01 */
} MotBank;

/* One entry of a character kind's motion table, with the start frames of its layers. */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[7];
    s16 frame0;         /* 0x08 */
    s16 frame1;         /* 0x0A */
} MotEntry12;

/* The same for the short table (8 bytes an entry). */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[3];
    s16 frame0;         /* 0x04 */
    s16 frame1;         /* 0x06 */
} MotEntry8;

void configure_actor_animation_track_candidate(Thing *t, MotBank *ms, s32 frame, u16 layer, f32 start, f32 blend);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
extern void (*D_007186E0[])(Thing *t);
void func_0058D2D0(Thing *t);
void Char_StartMotionIfNew(Thing *t, s32 motion, f32 start);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void request_spatial_actor_sound_bank12(Thing *o, s32 a, s32 b);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void func_0058D260(Thing *t);
void func_0062E1D0(Thing *t);
void Enemy_PickNextAction();
extern u8 gEnemySetTimer[];
void func_00701FE0(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void func_00708360(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00708430(Thing *t);
void func_0070E6D0(Thing *t, s32 a, s32 b);
s8 func_0070E890(Thing *t, f32 speed);
void func_0070D990(Thing *t);
void func_0070DA60(Thing *t);

void func_00701F10(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_0058D5F0(Thing *t, s32 a, s32 b);
void Enemy_RunHitReaction(Thing *t, s32 a);
void reroll_actor_step(Thing *t);
s32 func_00630940(Thing *t);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void func_0070E4B0(Thing *t, s32 motion, s32 b, f32 start);
s32 func_0070F9B0(Thing *t);
void func_0070DE40(Thing *t, u8 a, u8 b);

extern s16 D_0071A0D4[];
extern u8 D_24A590[8];
extern u8 D_24A5C8[8];
extern ActorD gPlayers[];
extern Vec3 D_0071C3B0[];
extern s16 D_249AC8[4];
extern s16 D_24AFCC;
s8 func_005DA7D0(EnemySet *set);
void func_005DA8D0(s32 x, s32 y);
s8 func_005DA960(u8 id, s32 t);
s32 Grid_FindOccupantUnder(u8 *area, f32 *pos);
s16 func_00346C50(const f32 *from, const f32 *to);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

extern u32 gWeapons[][0x11];
void serialize_actor_state_message_candidate(ActorD *t, s32 a);
s8 func_00586FD0(u8 item, ActorD *a);
s32 func_00631D60(ActorD *a, u8 item);
void func_00631EE0(ActorD *a, u8 item);
void request_actor_sound_or_class1_remap(ActorD *a, s32 x);

void Enemy35_StepDie();
void Enemy35_StepLieDown();
void func_0057A140(Enemy *t);
void func_0058BA50(Enemy *t);
void func_0058BB30();
void func_0058BCD0(Enemy *t);
void func_0058BD70();
void func_0058BF60();
void func_0058C260(Enemy *t);
void func_0058C310(Enemy *t);
void func_0058C3C0();
void func_0058C710();
void func_0058C850();
void func_0058C9F0();
void func_0058CCC0();

void (*D_00717E68[3])(Enemy *t) = {
    (void (*)(Enemy *t))Enemy35_StepLieDown, (void (*)(Enemy *t))func_0057A140, (void (*)(Enemy *t))Enemy35_StepDie,
};

void (*D_007186E0[8])(Enemy *t) = {
    (void (*)(Enemy *t))func_0058BA50, (void (*)(Enemy *t))func_0058BB30, (void (*)(Enemy *t))func_0058BCD0,
    (void (*)(Enemy *t))func_0058BD70, (void (*)(Enemy *t))func_0058BF60, (void (*)(Enemy *t))func_0058C260,
    (void (*)(Enemy *t))func_0058C310, (void (*)(Enemy *t))func_0058C3C0,
};

void *D_00718700[6] = {
    (void *)0x58c590, (void *)func_0058C710, (void *)func_0058C850, (void *)func_0058C9F0, (void *)func_0058CCC0,
    NULL,
};

s32 D_00750300[4] = {
    100, 100, 100, 103,
};

s32 D_00750310[8] = {
    100, 100, 103, 100, 100, 103, 100, 103,
};

/* Starts motion 0x12F, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when
   the animation ends.
   File 2 only. */
void f2_func_00561F90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x12F);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

/* Starts motion 0x130, then returns the actor to action 1 or moves it to action 4, substate 2 by its health when
   the animation ends.
   File 2 only. */
void func_00562040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x130);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        }
        break;
    }
}

/* Starts motion 0x132 and clears the actor's counters, then returns it to action 1 when the animation ends.
   File 2 only. */
void func_00562250(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x132);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005625B0(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x131 from frame 150 in action 4, or motion 0x64 otherwise, on all tracks.
   File 2 only. */
void func_00562920(Thing *t) {
    if (t->act[0] == 4) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x131, 150.0f, 0.0f);
        return;
    }
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x64, 0.0f, 0.0f);
    activate_actor_animation_track_banks(t);
}

/* Plays motion 0x96 or 0x97 with model bone 4 squashed to three quarters of its height, then returns the enemy to
   action 1 when it ends.
   File 2 only. */
void func_00569B70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0056A560(t, (t->act[3] & 1) + 0x96);
        func_0056A5D0(t, 0, 100.0f, 4.0f + t->motionTracks[0].endFrame);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0056A330(t, 1, 0);
        }
        func_0056A5D0(t, 1, 100.0f, 4.0f + t->motionTracks[0].endFrame);
        flmatScaleFactor33(((FlBone **)t->model->blockTable)[4]->local, 1.0f, 0.75f, 1.0f);
        break;
    }
}

/* Starts a motion with a contact descriptor, then moves the actor to its next state, or to a flagged one when its
   flag is set.
   File 2 only. */
void func_00579C50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0057A6E0(t, 0x15E);
        t->grabAnswer = 0;
        t->parts[33] &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xF, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            f2_func_0057A480(t, 1, 0);
        } else if (t->grabAnswer == 1) {
            if (func_0057E600(t)) {
                t->enemyFlags |= 0x2000;
                f2_func_0057A480(t, 2, 1);
            }
        }
        break;
    }
}

/* Sets the actor's byte 0x32 to 0xFF and flags 0x201, runs the handler for its current substate and then
   func_0057A790.
   File 2 only. */
void func_00579FA0(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    D_00717E68[t->act[1]](t);
    func_0057A790(t, 0);
}

/* Starts motion 0x12D and clears the actor's counters, then returns it to action 1 when the animation ends.
   File 2 only. */
void func_0057A140(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0057A6E0(t, 0x12D);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            f2_func_0057A480(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x12C from frame 110 in action 4, or motion 0x64 otherwise, on all tracks.
   File 2 only. */
void func_0057A730(Thing *t) {
    if (t->act[0] == 4) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x12C, 110.0f, 0.0f);
        return;
    }
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x64, 0.0f, 0.0f);
    activate_actor_animation_track_banks(t);
}

/* Starts motion id of the thing's kind on each layer of its bank, each at its start frame (layers past two use the
   first).
   File 2 only. */
void Enemy_StartMotionLayers(Thing *t, s16 id, f32 start, f32 blend) {
    MotEntry12 *table = gEnemyMotionTables[t->kind];
    MotEntry12 *entry;
    s32 frames[2];
    s32 frame;
    s32 i;
    MotBank *bank;

    if (table != NULL) {
        i = 0;
        entry = &table[id];
        bank = t->motions[entry->bank];
        t->motion = id;
        frames[0] = entry->frame0;
        frames[1] = entry->frame1;
        for (; i < bank->layers; i++) {
            frame = i < 2 ? frames[i] : frames[0];
            configure_actor_animation_track_candidate(t, bank, frame, i, start, blend);
            t->layers[i].motion = frame;
        }
    }
}

/* Starts motion id of the thing's kind on each layer of its bank that is not marked (byte 0x1FF of the layer), each at
   its start frame; a marked layer is only unmarked.
   File 2 only. */
void func_0057CC60(Thing *t, s16 id, f32 start, f32 blend) {
    MotEntry8 *table = (MotEntry8 *)gEnemyMotionTables[t->kind];
    MotEntry8 *entry;
    s32 frames[2];
    s32 frame;
    s32 i;
    MotBank *bank;
    u8 *layer;
    u8 *mark;

    if (table != NULL) {
        i = 0;
        entry = &table[id];
        bank = t->motions[entry->bank];
        t->motion = id;
        frames[0] = entry->frame0;
        frames[1] = entry->frame1;
        for (; i < bank->layers; i++) {
            layer = (u8 *)t + (i << 5);
            mark = layer + 0x1FF;
            if (*mark == 0) {
                frame = i < 2 ? frames[i] : frames[0];
                configure_actor_animation_track_candidate(t, bank, frame, i, start, blend);
                *(s16 *)(layer + 0x1F2) = frame;
            } else {
                *mark = 0;
            }
        }
    }
}

/* Tracks the actor's target, picks a new one in the chase substates and runs the handler for its current substate.
   File 2 only. */
void func_0058B9D0(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xC);
    if (t->act[1] >= 2 && t->act[1] < 5) {
        Thing_PickTarget(t, 0xFA);
    }
    D_007186E0[t->act[1]](t);
}

/* Starts motion 0, then moves the actor on when the animation ends or reacts to a target, with a sound for some
   actors.
   File 2 only. */
void func_0058BA50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Char_StartMotionIfNew(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D260(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_0058D2D0(t);
            if (t->posture == 0) {
                request_spatial_actor_sound_bank12(t, (random_number(1) & 1) + 4, 0);
            }
        }
        break;
    }
}

/* Plays motion 0 until the actor's timer runs out, then runs func_0058D2D0.
   File 2 only. */
void func_0058BCD0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Char_StartMotionIfNew(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            func_0058D2D0(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts motion 8 with the actor 108 below the height at 0x184, then runs its next step when the animation ends.
   File 2 only. */
void func_0058C260(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 8;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pos[1] = t->waterY - 108.0f;
        Char_StartMotionIfNew(t, 8, 0.0f);
        t->posture = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D2D0(t);
        }
        break;
    }
}

/* Starts motion 7 with the actor 108 below the height at 0x184, then runs its next step when the animation ends.
   File 2 only. */
void func_0058C310(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 8;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pos[1] = t->waterY - 108.0f;
        Char_StartMotionIfNew(t, 7, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D2D0(t);
        }
        break;
    }
}

/* Starts motion 0xF with the actor flagged, then moves it to action 4 when the animation ends.
   File 2 only. */
void func_0058D080(Thing *t) {
    t->noHitTimer = 0xFF;
    t->moveFlags |= 4;
    t->enemyFlags |= 0x301;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Char_StartMotionIfNew(t, 0xF, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D5F0(t, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x10 (or motion 0 outside action 4) on all tracks and activates the track banks.
   File 2 only. */
void func_0058DA60(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x10, 0.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}

/* Plays motion 0xF to its end, then moves the actor to action 1, substate 5.
   File 2 only. */
void func_005D6720(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotionSlow(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 5);
        }
        break;
    }
}

/* Plays motion 0x10 to its end, then moves the actor to action 1, substate 5.
   File 2 only. */
void func_005D67B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotionSlow(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 5);
        }
        break;
    }
}

/* Attacks with motion 0x11, with contact body 0xCD in scenes 0x15 to 0x17 and in room 0xC of scene 0x28, 0x2E
   elsewhere; runs the next step when it ends.
   File 2 only. */
void func_005D6F60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        Actor_ChangeMotionSlow(t, 0x11, 0.0f);
        if ((gOptions.scenario == 0x28 && gOptions.room == 0xC) || (gOptions.scenario >= 0x15
                && gOptions.scenario < 0x18)) {
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xCD, 1);
        } else {
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x2E, 1);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005D8CF0(t);
        }
        break;
    }
}

/* Attacks with motion 0x12, or 0x13 for variants 3 and 5, with two contact bodies, then runs the enemy's next step when
   the motion ends.
   File 2 only. */
void func_005D7060(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        if (t->unk4 == 3 || t->unk4 == 5) {
            Actor_ChangeMotionSlow(t, 0x13, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x31, 1);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x32, 1);
        } else {
            Actor_ChangeMotionSlow(t, 0x12, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x2F, 1);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x30, 1);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005D8CF0(t);
        }
        break;
    }
}

/* Starts motion 0x14, then runs the actor's next step when the animation ends.
   File 2 only. */
void func_005D7900(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        Actor_ChangeMotionSlow(t, 0x14, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005D8CF0(t);
        }
        break;
    }
}

/* Starts motion 0x16 with a timer and, in room 0x1B, sets event flag 0x3C when the timer ends.
   File 2 only. */
void func_005D7B00(Thing *t) {
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->knockDown = 0;
        Actor_ChangeMotionSlow(t, 0x16, 0.0f);
        t->timer1 = 0x3C / gFrameStep;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Actor_SetAction(t, 4, 0);
        }
        if (t->scenario == 0x1B) {
            if (--t->timer1 == 0) {
                if (!(D_0048FFF4[0] & 0x10000000)) {
                    EvFlag_PutAsOurs(0x3C, 1);
                }
            }
        }
        break;
    }
}

/* Starts motion 0x17 (or motion 0 outside action 4) on all tracks and activates the track banks.
   File 2 only. */
void func_005D9E40(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x17, 0.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}

/* Finds which of the four fixed points is closest to any visible player, within 1000 units, and puts the actor there
   with the point's yaw. Stores the distance in `distOut` when it is not NULL and returns the point's number, or -1 when
   there was none.
   File 2 only. */
s32 snap_actor_to_nearest_point(ActorD *a, f32 *distOut) {
    s16 i;
    s16 j;
    s16 bestIdx = -1;
    f32 *epos;
    f32 best = 1000.0f;
    f32 d;

    for (i = 0; i < D_24AFCC; i++) {
        if (gPlayers[i].active != 0 && gPlayers[i].visible != 0) {
            epos = gPlayers[i].pos;
            for (j = 0; j < 4; j++) {
                d = flvecCalcDistance(epos, (f32 *)&D_0071C3B0[j]);
                if (!(best <= d)) {
                    best = d;
                    bestIdx = j;
                }
            }
        }
    }
    if (bestIdx >= 0) {
        *(Vec3 *)a->pos = D_0071C3B0[bestIdx];
        a->rot[1] = D_249AC8[bestIdx];
        if (distOut != NULL) {
            *distOut = best;
        }
    }
    return bestIdx;
}

/* Finds the door an enemy takes next: in room 4 with byte 0xBBB clear it is 5, otherwise the one toward the next room
   on its set's route (func_005DA7D0, func_005DA960). Passes it on to func_005DA8D0 and returns it, or 0xFF when there
   is none.
   File 2 only. */
s32 func_005DA710(ActorD *a, s32 x) {
    s32 result = -1;
    s8 type;

    if (a->unkBB8.byte[3] == 0 && a->room == 4) {
        func_005DA8D0(x, 5);
        return 5;
    }
    type = func_005DA7D0(&gEnemySets[a->unkBB0]);
    if (type > 0) {
        result = func_005DA960(a->room, type & 0xFF);
        if (result >= 0) {
            func_005DA8D0(x, result & 0xFF);
        }
    }
    return result & 0xFF;
}

/* Loops the motion in act[3] for the actor's count (once unless it is motion 0), then picks another step, or answers a
   target found meanwhile.
   File 2 only. */
void func_0062A330(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, t->act[3]);
        activate_actor_animation_track_banks(t);
        if (t->act[3] != 0) {
            t->timer1 = 1;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                reroll_actor_step(t);
            }
        } else if (func_00630940(t)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Plays motion 7 once: picks another step when it ends, or answers a target found meanwhile.
   File 2 only. */
void func_0062A430(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 7);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            reroll_actor_step(t);
        } else if (func_00630940(t)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Starts motion 0x28, then runs the actor's next step or moves it to action 4 by its health when the animation
   ends.
   File 2 only. */
void func_0062D0A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x28);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_0062E1D0(t);
            } else {
                Scissortail_SetAction(t, 4, 0);
            }
        }
        break;
    }
}

/* Starts motion 8 for response 2 or 6, motion 9 for 7 and motion 0 for any other.
   File 2 only. */
void map_signed_response_kind_to_motion8_9_or_zero_and_activate(Thing *t, s8 k) {
    switch (k) {
    case 2:
    case 6:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        break;
    case 7:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 9);
        break;
    default:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0);
        break;
    }
    activate_actor_animation_track_banks(t);
}

/* Sends our character's state (message 6) once after flag unkFCA is set, when the entry of gWeapons for what it holds
   has bit 8.
   File 2 only. */
void func_00631CE0(ActorD *t) {
    if (t->type == 0 && t->kind == gGame.playerNo && (gWeapons[t->unkCB8][0] & 8) && t->unkFCA != 0) {
        serialize_actor_state_message_candidate(t, 6);
        t->unkFCA = 0;
    }
}

/* Per-frame work of the item in hand (bit 31 of the status word asked for it): clears that bit, then uses the item by
   the actor's class, whether the actor is the local player and whether the item is eligible.
   File 2 only. */
void update_held_item(ActorD *a) {
    u8 item = a->unkC8C;

    a->unkBB8.word &= 0x7FFFFFFF;
    if (item == 0) {
        return;
    }
    if (a->type == 0 && a->kind == gGamePlayerNo[0]) {
        if (func_00631D60(a, item) != 0) {
            func_00631EE0(a, item);
        }
    } else {
        if (a->type == 0 && (gRoomItems[item].flags & 0x40) != 0) {
            request_actor_sound_or_class1_remap(a, 1);
            return;
        }
        if (a->type == 1) {
            switch (func_00586FD0(item, a)) {
            case 0:
                request_actor_sound_or_class1_remap(a, 1);
                return;
            case 1:
                if (func_00631D60(a, item) == 0) {
                    return;
                }
                break;
            }
        }
        func_00631EE0(a, item);
    }
}

/* Heals the actor by mode: restores its full health and/or clears its status bits 1 and 2, then sends the actor state
   message.
   File 2 only. */
void restore_actor_by_mode(ActorD *a, u8 mode) {
    switch (mode) {
    case 1:
        a->hp = a->maxHp;
        break;
    case 2:
        a->unkBB8.word &= ~1;
        break;
    case 3:
        a->unkBB8.word &= ~2;
        break;
    case 4:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    case 5:
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    case 6:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~1;
        break;
    case 7:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~2;
        break;
    case 8:
        return;
    case 9:
        a->hp = a->maxHp;
        a->unkBB8.word &= ~1;
        a->unkBB8.word &= ~2;
        break;
    default:
        return;
    }
    serialize_actor_state_message_candidate(a, 0xE);
}

/* Works out where to stand `dist` away from the point at 0x524, along the direction at 0x530, and stores that spot and
   the heading back toward the point (0xABC and 0xAC8). Returns 0 when `range` is not zero and the actor's heading is
   further than that from the heading back, otherwise 1.
   File 2 only. */
s32 func_0063ACA0(ActorD *a, s16 range, f32 dist) {
    f32 origin[3];
    s16 ang;

    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    ang = func_00346C50(origin, a->probeNormal);
    if (range != 0) {
        if (!(flAbs((s16)(a->rot[1] - (ang + 0x7FFF + 1))) <= range)) {
            return 0;
        }
    }
    a->standPos[0] = a->unk524 + dist * func_003400C0(ang);
    a->standPos[2] = a->unk52C + dist * func_00340100(ang);
    a->standPos[1] = a->pos[1];
    a->standHeading = ang + 0x7FFF + 1;
    return 1;
}

/* Asks Grid_FindOccupantUnder about the point 100 units beyond the spot at 0xABC, in the quarter turn the actor faces, for
   the room object record 0xCC0, and returns whether it says yes.
   File 2 only. */
s32 func_0063DF80(ActorD *a) {
    f32 p[3];

    p[0] = a->standPos[0];
    p[1] = a->pos[1];
    p[2] = a->standPos[2];
    switch (((a->rot[1] + 0x2000) & 0xC000) >> 14) {
    case 0:
        p[2] += 100.0f;
        break;
    case 1:
        p[0] += 100.0f;
        break;
    case 2:
        p[2] -= 100.0f;
        break;
    case 3:
        p[0] -= 100.0f;
        break;
    }
    return Grid_FindOccupantUnder(&a->unkCC0, p) != 0;
}

/* Starts motion 0, counts down the actor's wait and moves it on, or reacts to a target.
   File 2 only. */
void func_00654A80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                Enemy_PickNextAction(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            hand_actor_over_to_target(t);
        }
        break;
    }
}

/* Plays motion 0 until the actor's timer runs out, then hands it over to its target.
   File 2 only. */
void func_00654FD0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            hand_actor_over_to_target(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts motion 0x1B with a contact descriptor, then runs the actor's next step when the animation ends.
   File 2 only. */
void func_00656BF0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        Actor_ChangeMotion(t, 0x1B, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xB, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            hand_actor_over_to_target(t);
        }
        break;
    }
}

/* Starts motion 0x1E with two contact descriptors, then moves the actor to action 1, substate 0xD when the
   animation ends.
   File 2 only. */
void func_00656E00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        Actor_ChangeMotion(t, 0x1E, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xCA, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xCB, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy_ChangeAction(t, 1, 0xD);
        }
        break;
    }
}

/* Plays motion 0xE to its end, then moves the actor to action 4, substate 0.
   File 2 only. */
void func_00657120(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_ChangeAction(t, 4, 0);
        }
        break;
    }
}

/* Starts motion 0xC, then runs the actor's next step or moves it to action 3, substate 4 by its health when the
   animation ends.
   File 2 only. */
void func_00657410(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotion(t, 0xC, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 3, 4);
            }
        }
        break;
    }
}

/* Starts motion 0xD, then runs the actor's next step or moves it to action 3, substate 4 by its health when the
   animation ends.
   File 2 only. */
void func_006574B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotion(t, 0xD, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 3, 4);
            }
        }
        break;
    }
}

/* Plays motion 0xE to its end, then moves the actor to action 4, substate 0.
   File 2 only. */
void f2_func_00657550(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_ChangeAction(t, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x10, then runs the actor's next step or moves it to action 4, substate 4 by its health when the
   animation ends.
   File 2 only. */
void func_006575E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotion(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                hand_actor_over_to_target(t);
            } else {
                Enemy_ChangeAction(t, 4, 4);
            }
        }
        break;
    }
}

/* Turns the actor by its previous state, starts motion 0x11, then moves it to action 4, substate 1 or 2 by its
   health when the animation ends.
   File 2 only. */
void func_006577B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0xE) {
            t->rot[1] += 0x71C7;
        } else if (t->motion == 0xF) {
            t->rot[1] += -0x8000;
        }
        Actor_ChangeMotion(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                Enemy_ChangeAction(t, 4, 1);
            } else {
                Enemy_ChangeAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Plays motion 0 until event flag 0x55 is set, then motion 1 to its end, and fades the enemy out by 8 a frame into
   action 4.
   File 2 only. */
void func_006F20D0(Thing *t) {
    u8 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F21E0(t, 0);
        break;
    case 1:
        if (gEventFlags[2] & 0x200000) {
            t->act[2]++;
            func_006F21E0(t, 1);
            func_005B29C0(t, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 3:
        v = t->color[3];
        if (v <= 7) {
            t->color[3] = 0xFF;
            t->visible = 0;
            t->act[0] = 4;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        } else {
            t->color[3] = v - 8;
        }
        break;
    }
}

/* Starts motion 7, then moves the actor to action 1, substate 8 once it passes frame 20.
   File 2 only. */
void func_006F3A70(Thing *t) {
    /* match: stored through an integer address, so the later byte stores do not share its register. */
    *(u8 *)((s32)t + 0xC9E) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 20.0f)) {
            t->unkC82 = 0;
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* Moves to the next phase, clears the actor's tilt, sets a countdown and a speed and starts motion 9.
   File 2 only. */
void func_006F4DE0(Thing *t) {
    t->act[2]++;
    t->rot[2] = 0;
    t->rot[0] = 0;
    t->timer1 = 30 / gFrameStep;
    t->unkD0 = 4.0f;
    func_006F7500(t, 9, 0.0f);
    activate_actor_animation_track_banks(t);
}

/* Starts motion 0x10, then starts motion 7 and moves the actor to action 1, substate 8 when the animation ends.
   File 2 only. */
void func_006F5A60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F7500(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_006F7500(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* Shows the actor, sets a wait from its data and starts its motion, then moves it on when the wait ends.
   File 2 only. */
void func_006F6C00(Thing *t) {
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->timer1 = t->params[8] * 10;
        FIELD(t, u8, 0xD3F) = 0;
        func_006F7500(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        Enemy_SetFullColour(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterActionStep(t, 1, 8);
        }
        break;
    }
}

/* Waits out the actor's timer in its current motion, then runs func_00701FE0.
   File 2 only. */
void func_006FE7E0(Thing *t) {
    t->moveFlags = 0xB;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->act[3] = 0;
            FIELD(t, u8, 0xC48) = 0;
            func_00701FE0(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step.
   File 2 only. */
void func_007000E0(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x43;
    case 0:
        t->act[2] = 1;
        t->parts[33] |= 1;
        func_00701F10(t, 0x1B, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00701FE0(t);
        }
        break;
    }
}

/* Reacts to a hit with the motion D_24A590 gives for its direction (0xB37), turning it half round first when motion
   D_0071A0D4 was playing, then runs func_00701FE0 when it ends.
   File 2 only. */
void func_00701AC0(Thing *t) {
    t->moveFlags = 4;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == (u16)t->layers[0].motion) {
            t->rot[1] += -0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
        }
        func_00701F10(t, D_24A590[FIELD(t, u8, 0xB37)], 0, 0.0f, 15.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00701FE0(t);
        }
        break;
    }
}

/* Counts down the actor's wait and, when it ends, moves it to its next step.
   File 2 only. */
void func_00704610(Thing *t) {
    t->moveFlags = 0xB;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0xFF:
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->act[3] = 0;
            FIELD(t, u8, 0xC48) = 0;
            func_00708430(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step.
   File 2 only. */
void func_00705370(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x3C;
    case 0:
        func_00708360(t, 0x1B, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        t->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00708430(t);
        }
        break;
    }
}

/* Tests whether the first motion layer is inside the strike window of one of four motions, like
   Thanatos_IsInStrikeFrames with this actor's own motions and frames.
   File 2 only. */
s32 func_00705410(Thing *t) {
    switch ((u16)t->layers[0].motion) {
    case 0x82:
        if (t->layers[0].frame >= 0.0f && t->layers[0].frame <= 28.0f) {
            return 1;
        }
        break;
    case 0xC8:
        if (t->layers[0].frame >= 26.0f && t->layers[0].frame <= 40.0f) {
            return 1;
        }
        break;
    case 0xC9:
        if (t->layers[0].frame >= 120.0f && t->layers[0].frame <= 148.0f) {
            return 1;
        }
        break;
    case 0xCA:
        if (t->layers[0].frame >= 134.0f && t->layers[0].frame <= 150.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Reacts to a hit with the motion D_24A5C8 gives for its direction (0xB37), turning it half round first when motion
   D_0071A0D4 was playing, then runs func_00708430 when it ends.
   File 2 only. */
void func_00707F10(Thing *t) {
    t->moveFlags = 4;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == (u16)t->layers[0].motion) {
            t->rot[1] += -0x8000;
            flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
        }
        func_00708360(t, D_24A5C8[FIELD(t, u8, 0xB37)], 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00708430(t);
        }
        break;
    }
}

/* Starts a motion in its first substate and steps the animation in its second.
   File 2 only. */
void func_00709C00(Thing *t) {
    switch (t->act[1]) {
    case 0:
        t->act[1]++;
        func_00709C60(t, 4, 0.0f);
        break;
    case 1:
        func_00709E40(t, 1.0f);
        break;
    }
}

/* Starts a motion and ticks it, then moves the actor on when the animation ends or a target appears.
   File 2 only. */
void func_0070BA50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0070E6D0(t, 0, 0);
        break;
    case 1:
        if (func_0070E890(t, 1.0f) > 0) {
            func_0070D990(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_0070DA60(t);
        } else if (t->params[6] > 0) {
            func_0070DA60(t);
        }
        break;
    }
}

/* Plays motion 0 with motion 0x29 on layers 4 and 5, then turns the actor half a turn and returns it to action 1 in the
   substate kept in act[3], unless func_0070F9B0 took over.
   File 2 only. */
void func_0070C2B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0070E6D0(t, 0, 8);
        func_0070E4B0(t, 0x29, 4, 0.0f);
        func_0070E4B0(t, 0x29, 5, 0.0f);
        break;
    case 1:
        if (func_0070E890(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->rot[1] += -0x8000;
        func_0070E6D0(t, 0, 0);
        if (!(s8)func_0070F9B0(t)) {
            func_0070DE40(t, 1, t->act[3]);
        }
        break;
    }
}

extern void (*jtbl_249724[1])(Thing *);
extern void (*jtbl_249740[2])(Thing *);
extern void (*jtbl_249798[2])(Thing *);
extern void (*jtbl_2497A0[1])(Thing *);
extern void *D_00718700[];
extern f32 gEnemySpeeds[][3];

void func_005B0270(Thing *t);
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x10]; void (*v[1])(Thing *t); } f_jtbl_00717C48;
} jtbl_00717C38;
#undef jtbl_00717C48
#define jtbl_00717C48 (jtbl_00717C38.f_jtbl_00717C48.v)
void Enemy_ForgetTargets();
extern f32 D_0047092C[];
s16 S16_ClampAbs(s16 v, s16 limit);
void func_0055E640(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00709D40(Thing *t, s32 motion, s32 layer);
extern s32 D_00750300[];
extern s32 D_00750310[];

/* Shows the actor with full colour as its step 0 begins, then runs the step from jtbl_249724 (func_00561D90).
   File 2 only. */
void func_00561D50(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_249724[t->act[1]](t);
}

/* Starts motion 0xF0; once its frame reaches 100 it runs func_005B0270 once (flagged in hasGoal), joins hits and
   collision again and plays sound 0xD; when the motion ends it returns to action 1, or with no health goes to
   action 4, substate 2.
   File 2 only. */
void func_00561D90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0xF0);
        t->hasGoal = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005625B0(t, 1, 0);
            } else {
                func_005625B0(t, 4, 2);
            }
        } else if (!(t->layers[0].frame < 100.0f) && t->hasGoal == 0) {
            t->hasGoal = 1;
            func_005B0270(t);
            t->contactFlags &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xD, 1);
        }
        break;
    }
}

/* Runs the actor's step from jtbl_00717C48: func_00562110, func_00562250, func_005622F0.
   File 2 only. */
void func_005620F0(Thing *t) {
    jtbl_00717C48[t->act[1]](t);
}

/* Step 0: starts motion 0x131, forgets its targets and plays sound 3, and waits its motion's length over the frame
   step more; then plays the motion out, counts the wait down (holding the motion) and goes to action 4, step 1.
   Substate 5 restarts motion 0x131 from frame 150 on all tracks and goes back to the wait.
   File 2 only. */
void func_00562110(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005628D0(t, 0x131);
        Enemy_ForgetTargets(t);
        request_spatial_actor_sound_bank12(t, 3, 0);
        t->timer1 += (s16)((s16)((MotionTrack *)&t->layers[0])->endFrame / gFrameStep);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            func_005625B0(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x131, 150.0f, 0.0f);
        break;
    }
}

/* Action 2: runs its step from jtbl_249740 (two steps).
   File 2 only. */
void func_00569C70(Thing *t) {
    jtbl_249740[t->act[1]](t);
}

/* Action 2: runs its step from D_00718700 (func_0058C590, func_0058C710, func_0058C850, func_0058C9F0,
   func_0058CCC0).
   File 2 only. */
void func_0058C570(Thing *t) {
    ((void (**)(Thing *))D_00718700)[t->act[1]](t);
}

/* Step 0 of action 2: plays motion 9 with two sounds and hides part 0 meanwhile, then comes up out of the water
   (158 below the water line) with motion 2, standing for a second, and swims on at its speed until its next step.
   File 2 only. */
void func_0058C590(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        t->parts[33] &= 0xFE;
        Char_StartMotionIfNew(t, 9, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x39, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x3A, 1);
        t->posture = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->parts[33] |= 1;
        }
        break;
    case 2:
        t->act[2]++;
        t->pos[1] = t->waterY - 158.0f;
        Char_StartMotionIfNew(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer1 = 0x3C / gFrameStep;
        t->posture = 1;
        break;
    case 3:
        if (--t->timer1 < 0) {
            func_0058D2D0(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][1]);
        break;
    }
}

/* Action 3 (hurt): cannot be hit once its health is gone, raises the hurt flag of its set and runs the step from
   jtbl_249798 (func_0058D000, func_0058D080).
   File 2 only. */
void func_0058CFA0(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    gEnemySets[t->set].dead |= 0x10;
    jtbl_249798[t->act[1]](t);
}

/* Hurt step 0: starts motion 0xE (unless already playing) standing, then hands over to func_0058D2D0 when it ends.
   File 2 only. */
void func_0058D000(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Char_StartMotionIfNew(t, 0xE, 0.0f);
        t->posture = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D2D0(t);
        }
        break;
    }
}

/* Action 4 (dead): runs its step from jtbl_2497A0 (func_0058D150).
   File 2 only. */
void func_0058D130(Thing *t) {
    jtbl_2497A0[t->act[1]](t);
}

/* Dead step 0: unhittable and out of others' notice; with no health left it starts motion 0x10 (turned back from
   motion 0xF's heading), marks its set dead and stands, then plays the motion on; sub-step 5 starts it again.
   File 2 only. */
void func_0058D150(Thing *t) {
    t->noHitTimer = 0xFF;
    t->moveFlags |= 4;
    t->enemyFlags |= 0x301;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        if (t->motion == 0xF) {
            t->rot[1] -= 0x416B;
        }
        Char_StartMotionIfNew(t, 0x10, 0.0f);
        activate_actor_animation_track_banks(t);
        gEnemySets[t->set].dead = 1;
        t->posture = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        Char_StartMotionIfNew(t, 0x10, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* The same step as the crow's func_005B7A30 through its own copy of Crow_SetMotion: rises by its speed, kept 20
   below the room's ceiling for variants other than 0, turning toward its target; when the countdown runs out, motion
   0xA and a cry.
   File 2 only. */
void func_006F4E50(Thing *t) {
    t->unkC82 = 1;
    t->pos[1] += t->unkD0;
    if (t->unk_4 != 0 && D_0047092C[0] - 20.0f <= t->pos[1]) {
        t->pos[1] = D_0047092C[0] - 20.0f;
    }
    t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 < 0) {
        t->act[2]++;
        func_006F7500(t, 0xA, 0.0f);
        activate_actor_animation_track_banks(t);
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}

/* Starts `motion` on each of the thing's layers, each layer's motion picked by func_00709D40, blended over 8 frames
   (no blend when no motion played yet), and records it as the thing's motion.
   File 2 only. */
void func_00709C60(Thing *t, s32 motion, f32 start) {
    f32 blend = 8.0f * gFrameStep;
    s32 i;

    if (t->motion == -1) {
        blend = 0.0f;
    }
    for (i = 0; i < (u8)t->layerCount; i++) {
        func_0055E640((DrawObjFull *)t, func_00709D40(t, motion, i), i, start, blend);
    }
    t->motion = motion;
    activate_actor_animation_track_banks(t);
}

/* The motion layer `layer` plays for func_00709C60's motion: 0x6A to 0x6D, and for motion 2 a random one of three
   from the kind's row (kind 0xF D_00750300, kind 0x2A D_00750310).
   File 2 only. */
s32 func_00709D40(Thing *t, s32 motion, s32 layer) {
    s32 m;

    switch (motion) {
    case 0:
        m = 0x6A;
        break;
    case 1:
        m = 0x6B;
        break;
    case 2:
        if (t->kind == 0xF) {
            m = D_00750300[layer] + (u16)random_number(1) % 3;
        } else if (t->kind == 0x2A) {
            m = D_00750310[layer] + (u16)random_number(1) % 3;
        }
        //! @bug For motion 2 of any other kind m is never set.
        break;
    case 3:
        m = 0x6C;
        break;
    case 4:
        m = 0x6D;
        break;
    default:
        m = 0x6A;
        break;
    }
    return m;
}
