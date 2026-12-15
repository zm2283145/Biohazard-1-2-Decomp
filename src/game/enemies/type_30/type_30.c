/* BOTH GAMES | game > enemies > type 30 > type_30.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "task.h"

extern EnemySet D_0071A030[];
extern void (*D_006DAD20[])(Thing *t);
extern void (*D_006DAD08[])(Thing *t);
extern void (*D_006DACD0[])(Thing *t);
extern u8 D_00386310[];
extern f32 D_00239DFC;
extern void (*D_006DACF8[])(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void select_actor_60bd20_secondary_specific_health_exit_candidate(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t);
void pick_random_step(Thing *t);
s16 Thing_GetPlayerBackAngle(Thing *t, s32 a);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step);
s32 S16_ClampAbs(s16 v, s16 lim);
extern u8 D_0023BF7C;
s16 func_00603480(void);
void seed_actor_variant(Thing *t);

/* Updates the actor's contact, looks for a target in phases 4 to 7, shows it on its first frame, and runs the
   handler for its current phase. */
void dispatch_actor_60bd20_primary_one_target(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0xB);
    if (t->act[1] >= 4 && t->act[1] < 8) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DACD0[t->act[1]](t);
}

/* Plays motion 0, counts down its wait, picks a random step when the wait runs out and reacts to a target. */
void tick_actor_60bd20_secondary_one_motion0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            s16 n = t->unkE - 1;

            t->unkE = n;
            if (n < 0) {
                pick_random_step(t);
            }
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        break;
    }
}

/* Idles in motion 1 until a target comes into range or the wait ends, then plays motion 2 and picks a step at
   random. */
void tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                t->act[2]++;
                switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 2);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            pick_random_step(t);
        }
        break;
    }
}

/* Starts motion 3, counts down the actor's wait, and chooses its approach or contact state when the wait runs out
   or the target is close. */
void func_005DB530(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->unkE - 1;

        t->unkE = n;
        if (n < 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else if (t->unkBD4 < 150.0f) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->unkBD8, t->unkBDA);
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
    }
}

/* Starts motion 3, turns the actor toward its target each frame, and chooses its approach or contact state when
   the wait runs out or it faces the target. */
void func_005DB710(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->unkE - 1;

        t->unkE = n;
        if (n < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->unkBD8, t->unkBDA);
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
    }
}

/* Shows the actor on its first frame at its resource scale and runs the handler for its current phase. */
void func_005DB980(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DACF8[t->act[1]](t);
}

/* Marks the actor's set, shows it on its first frame at its resource scale, and runs the handler for its current
   phase. */
void dispatch_actor_60bd20_primary_three(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DAD08[t->act[1]](t);
}

/* Starts a motion chosen by the actor's substate argument, then picks its next move from health, counters or
   target when the animation ends. */
void tick_actor_60bd20_primary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, t->act[3] + 9);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_60bd20_health_counter_recovery_or_target_decision_candidate(t);
        }
        break;
    }
}

/* Starts the recoil motion, turns the actor away from the player that hit it, then picks its next state from its
   health when the animation ends. */
void tick_actor_60bd20_primary_three_recoil(Thing *t) {
    Thing *ref = FIELD(t, Thing *, 0x11C);

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0xC);
        if (ref != NULL) {
            t->rot[1] = Thing_GetPlayerBackAngle(t, (s8)ref->kind);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 0);
            } else {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 3);
            }
        }
        break;
    }
}

/* Shows the actor on its first frame and runs the handler for its current phase. */
void func_005DCA20(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DAD20[t->act[1]](t);
}

/* Starts motion 0xF, turns the actor around and clears its counters, then returns it to primary state 1 when the
   animation ends. */
void tick_actor_60bd20_primary_four_flags(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0xF);
        t->rot[1] = t->rot[1] - 0x8000;
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
        }
        break;
    }
}

/* Starts motion 0x11, then hands the actor on to its health-based exit when the animation ends. */
void tick_actor_60bd20_primary_four_secondary(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_60bd20_secondary_specific_health_exit_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x12 and clears the actor's counters, then chooses its approach or contact state when the
   animation ends. */
void tick_actor_60bd20_primary_four_resume(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0x12);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        break;
    }
}

/* Sets the timers an enemy starts its action and step with: action 1 steps 1 to 7 and action 3 step 0; then picks
   the motion variant. */
void func_005DD730(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 2:
            t->unkE = func_00603480();
            break;
        case 3:
        case 5:
        case 6:
            t->unkE = (random_number(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 4:
            t->unkE = (random_number(1) % 0x1E + 0x1E) / D_0023BF7C;
            break;
        case 7:
            t->unkE = (random_number(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        }
        break;
    case 3:
        if (t->act[1] == 0) {
            t->unkE = random_number(1) % 3;
        }
        break;
    }
    seed_actor_variant(t);
}
