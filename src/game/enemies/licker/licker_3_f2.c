/* FILE 2 ONLY | game > enemies > licker > licker_3_f2.c */
/* Licker (type 0). */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
void activate_actor_animation_track_banks(Thing *t);
extern Vec3 D_006F4DC4[];
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void func_0057CC60(Thing *t, s32 motion, f32 start, f32 blend);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);

/* Starts motion 7 and runs the actor's idle animation, picking an idle variant when it becomes active. */
void func_005ED1A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unkBA3 == 2) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Plays recoil motion 0x23 and, when it ends, moves the actor on to its ground state. */
void tick_actor_61c3e0_primary_three_motion23(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 0);
        }
        break;
    }
}

/* Starts motion 0x2D, then moves the actor to action 4, substate 7 or 6 by its health when the animation ends. */
void func_005FB890(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 7);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 6);
            }
        }
        break;
    }
}

/* Routes the actor by its health and motion: to its dying state, a recovery state or its next action. */
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 4);
    } else if (t->unk520 == 0x21) {
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 1, 0xA);
    } else {
        choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
    }
}

/* Starts motion 0x2C or 0x30 in action 4, by substate, or motion 0 otherwise. */
void initialize_actor_61c3e0_motion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == 4) {
        if (t->act[1] == 3) {
            func_0057CC60(t, 0x2C, z, z);
        } else {
            func_0057CC60(t, 0x30, z, z);
        }
    } else {
        func_0057CC60(t, 0, z, z);
    }
    activate_actor_animation_track_banks(t);
}
