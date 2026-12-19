/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_choose_action.c */
/* Gamma hunter (type 23), both games: choosing its next action, starting an action and a motion, and starting to
   move about. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "gamma_hunter.h"

void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Picks the next action toward its target: idles when the target holds too little of its interest, otherwise walks
   on or attacks a target that is in reach, turning first when the target is well to the side.
   Both games. */
void GammaHunter_ChooseAction(Thing *t) {
    DrawObjFull *p = t->target;
    f32 dy;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->unkC25][t->targetIndex] < 250) {
        *(s16 *)t->unk10 = 0;
        GammaHunter_StartMoving(t);
        return;
    }
#ifdef VERSION_F2
    if (func_00583150(t)) {
        return;
    }
#else
    if (select_actor_surface_variant_transition_from_target_geometry_candidate(t)) {
        return;
    }
#endif
    switch ((s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x3FFC, 0x11, 120.0f)) {
    case 1:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
#ifndef VERSION_F2
    case 2:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
#endif
    case 3:
        t->act[0] = 1;
        if (t->targetDist < 120.0f) {
            t->act[1] = 3;
        } else {
            t->act[1] = 4;
        }
        break;
    case 4:
        if (t->inWater) {
#ifdef VERSION_F2
            if (*(s16 *)t->unkC <= 0 && (s8)test_actor_and_related_flag176_bit_zero_candidate(t) && p->inWater) {
                t->act[0] = 2;
                t->act[1] = 5;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
#else
            if (*(s16 *)t->unkC <= 0 && !(p->status & 0x800000) && p->inWater) {
                t->act[0] = 2;
                t->act[1] = 5;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
#endif
        } else {
            dy = p->pos[1] - t->pos[1];
#ifdef VERSION_F2
            if (*(s16 *)t->unkC <= 0 && (s8)test_actor_and_related_flag176_bit_zero_candidate(t) &&
                p->hp <= p->maxHp / 4 && flAbs(dy) < 20.0f) {
                t->act[0] = 2;
                t->act[1] = 3;
            } else if (t->targetDist < 120.0f && (p->motionKind == 0x31 || flAbs(dy) < 110.0f)) {
                t->act[0] = 2;
                t->act[1] = 7;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
#else
            if (*(s16 *)t->unkC <= 0 && p->hp <= p->maxHp / 4 && flAbs(dy) < 20.0f && !(p->status & 0x800000) &&
                (s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
                t->act[0] = 2;
                t->act[1] = 3;
            } else if (t->targetDist < 120.0f && (p->motionKind == 0x31 || flAbs(dy) < 110.0f)) {
                t->act[0] = 2;
                t->act[1] = 7;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
#endif
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && t->targetDist < 200.0f && (t->targetAngle < -0x3000 || t->targetAngle > 0x3000)) {
        t->act[3] = t->act[1];
        t->act[1] = 5;
    }
    GammaHunter_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Starts the given action at the given step and sets that step's timers.
   Both games. */
void GammaHunter_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    GammaHunter_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Starts a motion, blending into it for a time that depends on the action and on the motion before it; a motion
   that is already playing plays on.
   Both games. */
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur == 14 && motion == 3) {
                blend = -10.0f;
            } else if (cur == 5 && motion == 3) {
                blend = -20.0f;
            } else if (motion == 3 && (cur == 9 || cur == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && (motion == 9 || motion == 10)) {
                blend = 20.0f;
            } else if (cur == 3 && motion == 11) {
                blend = -10.0f;
            } else if (motion != 13 && motion != 14) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (motion == 0x1B || motion == 0x16 || motion == 0x17 || motion == 0x1C) {
                blend = -4.0f;
            } else if (motion == 0x11) {
                blend = -14.0f;
                or_primary_animation_track_flags_82(t);
            } else if (motion == 0x12) {
                blend = -16.0f;
                or_primary_animation_track_flags_82(t);
            }
        } else if (t->act[0] == 3 && t->act[1] == 3) {
            if (motion == 0x2B) {
                blend = -16.0f;
                or_primary_animation_track_flags_82(t);
            } else if (cur == 0x29 && motion == 0x33) {
                blend = 10.0f;
            }
        }
#ifdef VERSION_F2
        func_0057CC60(t, motion, start, blend);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_f2.c. */
/* Starts action 1: at step 0 (a pause), or, when it was already in step 0, at step 1 (walking) with a chance of 7
   in 10 in water and 9 in 10 on land.
   File 1 only. */
void GammaHunter_StartMoving(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        if (t->inWater != 0) {
            if (random_number(1) % 10 < 3) {
                t->nextStep = 0;
            } else {
                t->nextStep = 1;
            }
        } else {
            if (random_number(1) % 10 <= 0) {
                t->nextStep = 0;
            } else {
                t->nextStep = 1;
            }
        }
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    GammaHunter_SetStepTimers(t);
    t->tellOthers = 1;
}
