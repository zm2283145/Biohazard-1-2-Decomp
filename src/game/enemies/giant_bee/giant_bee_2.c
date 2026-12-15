/* BOTH GAMES | game > enemies > giant bee > giant_bee_2.c */
/* Giant bee (type 6): starting its motions and actions, and turning. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_0023BF7C; /* frames per game frame */
extern f32 D_006FC1E8[]; /* the point the bees with unk4 at 1 stay near */
extern void (*D_0023B078[2])(Thing *t); /* by unk4: how it picks an action toward its target */

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);
s16 func_00346C50(const f32 *from, const f32 *to);
void add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate(Thing *t, s16 a);
s16 S16_ClampAbs(s16 v, s16 lim);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
#ifdef VERSION_F2
void func_0057CB50(Thing *t, s16 motion, f32 start, f32 blend);
#endif

/* Starts a motion, blending into it over 10 frames except in action 0 and, in action 1, from motions 5, 9 and 10 and
   into 3. A motion that is playing already plays on. */
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 10.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (cur == 9 || cur == 10) {
                blend = 0.0f;
            } else if (cur == 5) {
                blend = 0.0f;
            } else if (motion == 3) {
                blend = 0.0f;
            }
        }
#ifdef VERSION_F2
        func_0057CB50(t, motion, start, blend);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

void variant_e_transition_field_reads(Thing *t);
s16 func_00603480(void);

/* Sets the wait (unkE) and the heading to keep (unkC) that a step of action 1 starts with. */
#ifdef NON_MATCHING /* the same 174 instructions; the action and the constants are in other registers */
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = (random_number(1) % 600 + 300) / D_0023BF7C;
            break;
        case 4:
            if (t->unkBE8[0] == 1 && (t->unkBE8[1] == 0xB || t->unkBE8[1] == 4 || t->unkBE8[1] == 0xF)) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            t->unkE = 30;
            break;
        case 8:
            *(s16 *)t->unkC = random_number(1) & 1;
            t->unkE = (random_number(1) & 0xFFFF) % 2 * 30 + 30;
            break;
        case 14:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 0xF) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            t->unkE = ((random_number(1) % 6 + 3) * 30) / D_0023BF7C;
            break;
        case 11:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            break;
        case 15:
            *(s16 *)t->unkC = t->unk9A;
            t->unkE = (random_number(1) % 3 + 1) * 10;
            break;
        case 16:
            *(s16 *)t->unkC = t->unk9A;
            t->unkE = (random_number(1) % 3 + 1) * 10;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    variant_e_transition_field_reads(t);
}
#endif

/* Starts an action at a step. */
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* Turns it toward the point D_006FC1E8 when unk4 is 1, else toward its target. */
void turn_actor_6c_toward_fixed_point_for_variant_one_or_cached_bearing_candidate(Thing *t) {
    s16 a;

    if (t->unk4 == 1) {
        a = func_00346C50(t->pos, D_006FC1E8) - t->rot[1];
    } else {
        a = t->unkBD8;
    }
    add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate(t, a);
}

/* Turns it by the angle a, at most 0xCCD a call; an angle of 0x38E (5 degrees) or less is left. */
void add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate(Thing *t, s16 a) {
    if (a >= 0x38F || a < -0x38E) {
        t->rot[1] += S16_ClampAbs(a, 0xCCD);
    }
}

/* Starts action 3 at step 9 from the floor, 7 from a wall and 10 from the ceiling or in the air (unkBA3). */
void select_actor_6c_primary_three_special_alignment_reaction_candidate(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 0:
        t->act[1] = 9;
        break;
    case 1:
        t->act[1] = 7;
        break;
    case 2:
        /* @bug: no break, so step 8 (it lets go of the ceiling) becomes step 10. */
        t->act[1] = 8;
    case 3:
        t->act[1] = 10;
        break;
    }
}

/* Picks the next action toward its target, in the way unk4 says. */
void save_actor_6c_state_and_dispatch_variant_contact_action_candidate(Thing *t) {
    if (t->target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        D_0023B078[t->unk4](t);
    }
}

/* Flies on: action 1, step 14 when unk4 is 1, else step 4. */
void select_actor_6c_primary_one_variant_default_four_or_e_candidate(Thing *t) {
    if (t->unk4 == 1) {
        save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0xE);
    } else {
        save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
    }
}
