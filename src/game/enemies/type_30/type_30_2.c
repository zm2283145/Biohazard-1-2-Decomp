/* BOTH GAMES | game > enemies > type 30 > type_30_2.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, void *p, u32 range, s32 a, f32 far);
void pick_random_step(Thing *t);
void Enemy30_SetStepTimers(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/type_30_9_f2.c. */
/* Starts motion, blending by 10 in action 1 (except from motions 7, 0xC and 0xF) and, in action 2, from motion 8; the
   same motion just runs on.
   File 1 only. */
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur != 7 && cur != 0xC && cur != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (cur == 8) {
                blend = 10.0f;
            }
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Picks what to do about its target. Without one it goes on as it was; when it knows the target too little (unkBF8
   under 250) it idles. It attacks (action 2) when it can hit the target, comes closer (action 1, step 5 or 6) when it
   is over 300 away, and otherwise turns to it (step 7) or stands (step 4).
   Both games. */
void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t) {
    s8 next = 0;
    void *p = t->target;
    u16 r;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->unkC25][t->targetIndex] < 250) {
        pick_random_step(t);
        return;
    }
    if (test_and_apply_related_actor_interaction_admission_candidate(t, p, 0x3FFC, 0xB, 300.0f)) {
        next = 4;
    } else if (!(t->targetDist <= 300.0f)) {
        next = 1;
    }
    switch (next) {
    case 1:
        r = random_number(1);
        t->act[0] = 1;
        if ((s16)(r & 0xF) < 2) {
            t->act[1] = 5;
        } else {
            t->act[1] = 6;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 4:
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    default:
        t->act[0] = 1;
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[1] = 7;
        } else {
            t->act[1] = 4;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
    Enemy30_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36
   1).
   Both games. */
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy30_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Starts a jump or fall: from its upward speed v (0xD04), the height h to fall and the gravity step, works out how many
   frames it takes (unkE).
   Both games. */
void initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v;
    t->unkD0 = step;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* After a hit that knocked it down (step 0 or 4): action 4 at step 2 or 6 when it is dead, 1 or 5 when it is alive.
   Both games. */
void select_actor_60bd20_secondary_specific_health_exit_candidate(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 2);
        } else if (t->act[1] == 4) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 1);
        } else if (t->act[1] == 4) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 5);
        }
    }
}

/* After a hit: dead it starts action 4 at step 7, and alive but worn down (unkC2E at 1000) at step 4; otherwise it
   picks what to do about its target.
   Both games. */
void select_actor_60bd20_health_counter_recovery_or_target_decision_candidate(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->hp > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 4);
        } else {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 7);
        }
    } else {
        choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
    }
}

/* Starts a jump that rises for n whole frames: n from the speed v, the height h and the gravity step, the upward speed
   (0xD04) n times the step. Returns 2 * n, the frames to land on the same level.
   Both games. */
f32 derive_actor_60bd20_symmetric_ballistic_duration_and_vertical_step_candidate(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;
    f32 n = (s32)((-v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step);

    t->unkD0 = step;
    FIELD(t, f32, VER(0xD04, 0xD1C)) = n * step;
    return 2.0f * n;
}
