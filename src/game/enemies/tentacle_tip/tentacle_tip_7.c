/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_7.c */
/* Severed tentacle tip (type 55).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is:
 *
 *   action 1  moving     steps 0 to 2 idle, 3 waits with a target, 4 and 5 crawl to it, 6 turns to it, 7 and 8 go
 *                        for a pickup
 *   action 2  attacking
 *   action 4  dying      step 3 fades it out
 *   action 5  hidden, or coming back: step 4 waits for its enemy set, 6 for a target, 8 for its respawn point */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "thing.h"

/* Four angles copied as one value. */
typedef struct {
    s16 x, y, z, w;
} Rot4;

/* Where an enemy comes back into a room, from the room's respawn points (.epp). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} SpawnRecord;

extern EnemySet gEnemySets[];
extern DrawObjFull gPlayers[];        /* the players */
extern s8 D_0023BE14;                   /* how many players */
extern f32 D_3967D8[][15];              /* where the room's items lie (pos of gRoomItems) */
extern u16 gOptionsRoom[];                /* the room, its variant */
extern u8 gFrameStep;                   /* frames per game frame */
extern void (*D_006D80E0[])(Thing *t);  /* its actions */
#ifdef VERSION_F2
extern void (*D_0071A2C0[])(Thing *t);  /* File 2's */
void func_005BCAF0(Thing *t);
#endif
extern void (*gHitEffects[])(Thing *t, s32 lim);

s32 get_first_room_owner(u16 room);
u8 ItemObj_FindNearestPickup(f32 *pos, u8 *out);
void activate_actor_animation_track_banks(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 n);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
s16 Thing_GetTargetAngle(Thing *t, void *target);
f32 Enemy_MeasureTargetDistance();
s32 TentacleTip_HandleHit(Thing *t);
void func_005B7E40(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);
void hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
s32 is_session_submode_1_or_2(void);
void *memset(void *p, s32 c, u32 n);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
f32 read_category_resource_float_at_bba_index(Thing *t);
SpawnRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void spawn_linked_effects_72_73_74(Thing *t);
void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(void *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);

#ifndef VERSION_F2
void Enemy_PlayLoopingMotion();
void TentacleTip_Init();
void dispatch_variant_f_persistent_hidden();
void dispatch_variant_f_primary_one();
void dispatch_variant_f_primary_two();
void dispatch_variant_f_terminal_action_four();
#endif

#ifndef VERSION_F2
/* Actions. */
void (*D_006D80E0[6])(Enemy *t) = {
    (void (*)(Enemy *t))TentacleTip_Init, (void (*)(Enemy *t))dispatch_variant_f_primary_one,
    (void (*)(Enemy *t))dispatch_variant_f_primary_two, (void (*)(Enemy *t))Enemy_PlayLoopingMotion,
    (void (*)(Enemy *t))dispatch_variant_f_terminal_action_four,
    (void (*)(Enemy *t))dispatch_variant_f_persistent_hidden,
};
#endif

#ifdef VERSION_F1
/* Stays in motion 0, visible, until its enemy set may start (byte 0x2E). Then, if it is ours to run and a pickup is
   near, it starts action 5, step 5 with the pickup's number in act[3] and tells the others.
   File 1 only. */
void TentacleTip_WaitForItem(Thing *t) {
    u8 pick;
    u8 owner;

    t->moveFlags |= 1;
    t->noHitTimer = 0;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        owner = gGamePlayerNo[0];
        if (owner == get_first_room_owner(t->scenario) && gEnemySets[t->set].released != 0) {
            pick = ItemObj_FindNearestPickup(t->pos, t->unkC44);
            if (pick != 0) {
                t->unkC2B = 6;
                gEnemySets[t->set].hiddenStep = 6;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 5);
                t->act[3] = pick;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Heads its route at the pickup of act[3] and stays in motion 0 (sound 9 at frame 14) until another pickup, or none, is
   the nearest one. After a wait it then goes for the new one (action 1, step 7) or for its target.
   File 1 only. */
void TentacleTip_HeadForItem(Thing *t) {
    u8 pick;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        t->pickup = t->act[3];
        *(Vec3 *)t->unkC44 = *(Vec3 *)D_3967D8[t->pickup];
        break;
    case 1:
        pick = ItemObj_FindNearestPickup(t->pos, t->unkC44);
        if (t->pickup != pick) {
            t->act[2]++;
            t->pickup = pick;
        }
        if (t->layers[0].frame == 14.0f) {
            request_spatial_actor_sound_bank12(t, 9, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (--t->timer1 < 0) {
            if (t->pickup == 0) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
            } else {
                set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 7);
                t->act[3] = t->pickup;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

#endif

/* The tentacle tip's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves it and tells the others what it did.
   File 2 does not check the pool floor, hide it or ask the session mode, and uses its own action table and root motion.
   Both games. */
void TentacleTip_Update(Thing *t) {
    s32 r;
    void *target;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    t->enemyFlags |= 0x201;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Thing_GetTargetAngle(t, target);
    }
    if (t->hitPending != 0) {
        r = TentacleTip_HandleHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_005B7E40(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
#ifdef VERSION_F2
    D_0071A2C0[t->act[0]](t); /* File 2 does not check the pool floor or hide it */
    if (t->unkC82 == 0) {
        func_005BCAF0(t);
#else
    TentacleTip_CheckPoolFloor(t);
    hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(t);
    D_006D80E0[t->act[0]](t);
    if (t->unkC82 == 0) {
        TentacleTip_ApplyRootMotion(t);
#endif
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
#ifdef VERSION_F1
    if (is_session_submode_1_or_2() == 1) {     /* match: the answer goes unused, but the test stays */
        return;
    }
#endif
}


/* Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor when
   the room has none, and starts action 5, step 9.
   File 2 neither refills its health nor clears its dead flag, and stops (step 0xFF) when its set has staysDead 2 or
   the room has no respawn point; it starts step 1 instead of 9.
   Both games. */
void TentacleTip_Respawn(Thing *t) {
    SpawnRecord *record;
    f32 f;

    t->moveFlags |= 1;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
#ifndef VERSION_F2
        t->hp = t->maxHp;
#endif
        f = read_category_resource_float_at_bba_index(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
#ifdef VERSION_F2
        if (gEnemySets[t->set].staysDead == 2) {
            t->act[2] = 0xFF;
        }
#else
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
#endif
        break;
    case 1:
        if (--t->timer1 < 0) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(gOptionsRoom[0],
                    gOptionsRoom[1],
                                                                                     t->params[9]);
#ifdef VERSION_F2
            /* File 2 gives up when the room has no respawn point, and starts step 1 instead of 9 */
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                t->unkC2B = 2;
                gEnemySets[t->set].hiddenStep = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 1);
            } else {
                t->act[2] = 0xFF;
            }
#else
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
            } else {
                t->pos[1] = 400.0f + t->floorY;
            }
            t->unkC2B = 0xA;
            gEnemySets[t->set].hiddenStep = 0xA;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 9);
#endif
        }
        break;
    }
}

#ifdef VERSION_F1
/* Fades it out over a second, getting flatter as it goes, then starts action 5, step 8. Coming from action 2 it also
   starts effects 0x72 to 0x74 and sound 0xC.
   File 1 only. */
void TentacleTip_FadeOut(Thing *t) {
    f32 f;
    s32 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        f = read_category_resource_float_at_bba_index(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        t->timer1 = t->timer3 = 60 / gFrameStep;
        t->hp = 0;
        if (t->prevAct[0] == 2) {
            spawn_linked_effects_72_73_74(t);
            request_spatial_actor_sound_bank12(t, 0xC, 0);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->unkC2B = 9;
            gEnemySets[t->set].hiddenStep = 9;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 8);
        } else {
            n = t->timer1 * 0xFF / t->timer3;
            t->color[0] = t->color[1] = t->color[2] = n;
            t->scale[1] = (f32)t->timer1 / (f32)t->timer3;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

#endif

/* Answers a hit: takes the damage it was dealt and, when that kills the tip, marks its enemy set as dead, starts
   the step of action 4 that suits how it was hit and what it was doing, and returns 1; otherwise returns 0.
   File 2 has no special case for step 4 of action 5.
   Both games. */
s32 TentacleTip_HandleHit(Thing *t) {
    void *held = Enemy_FindAttacker(t);

    t->attacker = held;
    if (*(s32 *)&t->pad120[0x138 - 0x120] <= 0) {
        return 0;
    }
    gHitEffects[t->parts2[1]](t, 0x37);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (*(s32 *)&t->pad120[0x138 - 0x120] > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    if ((s8)Enemy_ApplyHitDamage(t, held, 1000) == 1) {
        gEnemySets[t->set].dead = 1;
    } else {
        return 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        t->parts[33] |= 1;
        t->act[0] = 4;
        t->act[1] = 2;
    } else if (t->act[0] == 4) {
        return 0;
#ifndef VERSION_F2
    } else if (t->act[0] == 5 && t->act[1] == 4) { /* File 2 has no special case for step 4 of action 5 */
        t->act[0] = 4;
        t->act[1] = 4;
#endif
    } else {
        t->act[0] = 4;
        if (t->parts2[0] == 2) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

#ifdef VERSION_F2
void TentacleTip_Init();
void Enemy_StepWithInterest4();
void dispatch_variant_f_primary_two();
void Enemy_PlayLoopingMotion();
void dispatch_variant_f_terminal_action_four();
void dispatch_variant_f_persistent_hidden();
void (*D_0071A2C0[6])(Thing *t) = { (void (*)(Thing *))TentacleTip_Init, (void (*)(Thing *))Enemy_StepWithInterest4, (void (*)(Thing *))dispatch_variant_f_primary_two, (void (*)(Thing *))Enemy_PlayLoopingMotion, (void (*)(Thing *))dispatch_variant_f_terminal_action_four, (void (*)(Thing *))dispatch_variant_f_persistent_hidden };
#endif
