/* FILE 1 ONLY | game > enemies > leechman > leechman_choose_action_f1.c */
/* Leechman (type 27), File 1: picking its next action and step, starting its motions and actions, and the room and
 * attack checks they use. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"

/* A vector that is copied as a whole, float by float. */
typedef struct {
    f32 v[3];
} ThingV3;

/* The leechman's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[VER(0xD2C, 0xD44)];
    s16 wait;                /* 0xD2C (File 2: 0xD44): frames before it leaves its room */
    s16 unkD2E;              /* 0xD2E (File 2: 0xD46) */
} Leechman;

extern u8 gFrameStep; /* frames per game frame */

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a,
                                                                         f32 far);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);
s32 Leechman_FindTargetOrItem(Thing *t);
s32 Leechman_CanAttackNearTarget(Thing *t);
s32 Leechman_ShouldLeaveRoom(Thing *t);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit,
                                                                  f32 *normal);
void Leechman_ChooseIdleStep(Thing *t);
void Leechman_StartAction(Thing *t, s32 act, s32 step);
void Leechman_SetStepTimers(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void or_primary_animation_track_flags_82(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

ThingV3 D_006D7008 __attribute__((aligned(8))) = {
    { 0.0f, 110.0f, 120.0f },
};

/* Starts a motion, blending into it over 40 frames except into 5 (and from it into 6), 0xF to 0x16, 0x21 and 0x22.
   Walking (2, 3) into 0 or 0xE sets two flags of the motion layer first. A motion that is playing already plays on.
   File 1 only. */
void Leechman_PlayMotion(Thing *t, s32 motion,
                                                                                         f32 start) {
    f32 blend = 40.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 5 || motion == 0x21 || motion == 0x22) {
            blend = 0.0f;
        } else if (motion >= 15 && motion <= 22) {
            blend = 0.0f;
        } else if (motion == 6 && cur == 5) {
            blend = 0.0f;
        }
        if ((cur == 2 || cur == 3) && (motion == 14 || motion == 0)) {
            or_primary_animation_track_flags_82(t);
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Idles (action 1), or leaves its room (step 11) when it should. From one idle step it picks the next: step 0, 1 and 2
   one time in 16 each, else 3. From another step it starts at 0, with the motion that leads there from the old one, and
   waits a minute before it leaves.
   File 1 only. */
void Leechman_ChooseIdleStep(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    ((Leechman *)t)->unkD2E = 0;
    if ((s8)Leechman_ShouldLeaveRoom(t)) {
        Leechman_StartAction(t, 1, 0xB);
        return;
    }
    if (t->act[0] == 1 && t->act[1] >= 0 && t->act[1] < 4) {
        switch (random_number(1) & 0xF) {
        case 0:
            t->nextStep = 0;
            break;
        case 1:
            t->nextStep = 1;
            break;
        case 2:
            t->nextStep = 2;
            break;
        default:
            t->nextStep = 3;
            break;
        }
    } else {
        ((Leechman *)t)->wait = 3600 / gFrameStep;
        t->nextStep = 0;
        switch (t->motion) {
        case 0xE:
        case 0x12:
        case 0x16:
            t->act[2] = 10;
            break;
        case 3:
            t->act[2] = 5;
            break;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Leechman_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Picks the next action toward its target: an attack (action 2) when it may and the target is in reach, else going for
   it (action 1, step 5, or 4 within 100), after a turn (step 6) when the target is behind it. Idles when it no longer
   finds a target or an item to go for.
   File 1 only. */
void Leechman_ChooseAction(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    ThingV3 off = D_006D7008;
    DrawObjFull *p = t->target;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((u8)Leechman_FindTargetOrItem(t) == 0) {
        Leechman_ChooseIdleStep(t);
        return;
    }
    if (t->act[0] == 1 && t->act[1] == 8) {
        return;
    }
    if ((p->status & 0x20000000) && t->targetDist <= 350.0f &&
        query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
            t, off.v, (s16)Enemy_GetBearingToPlayer(t, p->kind), hit, normal) == 2) {
        Leechman_StartAction(t, 1, 0xE);
        return;
    }
    if (Leechman_CanAttackNearTarget(t)) {
        if (flAbs(p->pos[1] - t->pos[1]) < 20.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else {
            t->act[0] = 2;
            t->act[1] = 0;
        }
    } else if (test_and_apply_related_actor_interaction_admission_candidate(t, p, 0x8000, 0x15, 350.0f)) {
        if (t->prevAct[0] != 2 && *(s16 *)t->unkC == 0) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else if (!(t->targetDist <= 100.0f)) {
            t->act[0] = 1;
            t->act[1] = 5;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
    } else if (!(t->targetDist <= 100.0f)) {
        t->act[0] = 1;
        t->act[1] = 5;
    } else {
        t->act[0] = 1;
        t->act[1] = 4;
    }
    if (t->motion == 0xE || t->motion == 0x12 || t->motion == 0x16) {
        if (t->act[0] == 1 && (t->act[1] == 0 || t->act[1] == 4)) {
            t->act[2] = 10;
        }
    } else if (t->act[0] == 1 && (t->act[1] == 4 || t->act[1] == 5) && (t->targetAngle < -0x4000
            || t->targetAngle > 0x4000)) {
        t->act[0] = 1;
        t->act[1] = 6;
    }
    if (t->act[0] == 2) {
        ((Leechman *)t)->unkD2E = 0;
    }
    Leechman_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Starts an action at a step.
   File 1 only. */
void Leechman_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Leechman_SetStepTimers(t);
    t->tellOthers = 1;
}

s32 is_session_offline(void);
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a,
                                                                         f32 far);

/* Whether the leechman may not come out in a room. Only with session mode 0: not in room 0x1B, and in room 0x20 only
   the one whose scene flag (unkBA9) is 2.
   File 1 only. */
s32 Leechman_IsRoomClosed(u8 flag, u16 room) {
    if (!is_session_offline()) {
        return 0;
    }
    if (room == 0x1B) {
        return 1;
    }
    if (flag != 2) {
        if (room == 0x20) {
            return 1;
        }
    }
    return 0;
}

/* Whether its target is within 100, can be attacked, and both stand on ordinary floors (bit 0 of their ids clear).
   File 1 only. */
/* match: three early returns give the original's branch over the second one. */
s32 Leechman_CanAttackNearTarget(Thing *t) {
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return 0;
    }
    if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
        return 0;
    }
    if ((s8)test_and_apply_related_actor_interaction_admission_candidate(t, target, 0x8000, 0x15, 100.0f)) {
        return 1;
    }
    return 0;
}
