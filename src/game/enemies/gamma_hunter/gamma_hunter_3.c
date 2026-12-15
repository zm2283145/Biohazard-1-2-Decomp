/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_3.c */
/* Gamma hunter (type 23): picking its next action, and starting its motions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"

s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 select_actor_surface_variant_transition_from_target_geometry_candidate(Thing *t);
#ifdef VERSION_F2
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
s32 func_00583150(Thing *t); /* File 2's own version of the surface variant selection */
#endif
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(Thing *t);
void func_0057D780(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void or_primary_animation_track_flags_82(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Picks the next action toward its target. It idles when the target holds its interest too little (unkBF8 under 250);
   otherwise it goes on in action 1, step 3 or 4, or attacks (action 2) a target in reach, after a turn (step 5) when
   one nearby is well to the side. */
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t) {
    DrawObjFull *p = t->target;
    f32 dy;

    if (p == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        *(s16 *)t->unk10 = 0;
        reset_actor_family_to_primary_one_with_random_idle_choice_candidate(t);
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
        if (t->unkBD4 < 120.0f) {
            t->act[1] = 3;
        } else {
            t->act[1] = 4;
        }
        break;
    case 4:
        if (FIELD(t, u8, 0x188)) {
#ifdef VERSION_F2
            if (*(s16 *)t->unkC <= 0 && (s8)test_actor_and_related_flag176_bit_zero_candidate(t) && p->unk188) {
#else
            if (*(s16 *)t->unkC <= 0 && !(p->unkBA0 & 0x800000) && p->unk188) {
#endif
                t->act[0] = 2;
                t->act[1] = 5;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
        } else {
            dy = p->unk38[1] - t->pos[1];
#ifdef VERSION_F2
            if (*(s16 *)t->unkC <= 0 && (s8)test_actor_and_related_flag176_bit_zero_candidate(t) &&
                p->unk544 <= p->unk546 / 4 && flAbs(dy) < 20.0f) {
#else
            if (*(s16 *)t->unkC <= 0 && p->unk544 <= p->unk546 / 4 && flAbs(dy) < 20.0f && !(p->unkBA0 & 0x800000) &&
                (s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
#endif
                t->act[0] = 2;
                t->act[1] = 3;
            } else if (t->unkBD4 < 120.0f && (p->unk54F == 0x31 || flAbs(dy) < 110.0f)) {
                t->act[0] = 2;
                t->act[1] = 7;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && t->unkBD4 < 200.0f && (t->unkBD8 < -0x3000 || t->unkBD8 > 0x3000)) {
        t->act[3] = t->act[1];
        t->act[1] = 5;
    }
    func_0057D780(t);
    t->unkC36 = 1;
}

/* Starts an action at a step. */
void set_actor_family_primary_substate_and_reinitialize_phase_timer(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0057D780(t);
    t->unkC36 = 1;
}

/* Starts a motion, with a blend time that depends on the action and the motion before it (some are negative). A motion
   that is playing already plays on. */
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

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
/* Starts action 1 at step 0, or, when it was there already, at step 1 at a chance of 7 in 10 (9 in 10 when unk188 is
   0). */
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        if (FIELD(t, u8, 0x188) != 0) {
            if (random_number(1) % 10 < 3) {
                t->unkBA0 = 0;
            } else {
                t->unkBA0 = 1;
            }
        } else {
            if (random_number(1) % 10 <= 0) {
                t->unkBA0 = 0;
            } else {
                t->unkBA0 = 1;
            }
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_0057D780(t);
    t->unkC36 = 1;
}
