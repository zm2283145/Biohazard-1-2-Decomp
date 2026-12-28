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

extern EnemySet gEnemySets[];
extern void (*D_006DAD20[])(Thing *t);
extern void (*D_006DAD08[])(Thing *t);
extern void (*D_006DACD0[])(Thing *t);
extern u8 gEnemySetTimer[];
extern f32 D_00239DFC;
extern void (*D_006DACF8[])(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void select_actor_60bd20_secondary_specific_health_exit_candidate(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t);
void pick_random_step(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step);
s32 S16_ClampAbs(s16 v, s16 lim);
extern u8 gFrameStep;
s16 Enemy_RandomWaitFrames(void);
void seed_actor_variant(Thing *t);

#ifndef VERSION_F2
void func_005DB7E0();
void tick_actor_60bd20_primary_effect();
void tick_actor_60bd20_primary_four_effect();
#endif
void Enemy30_ApproachStep(Enemy *t);
void Enemy30_TurnToTargetStep(Enemy *t);
void Type30_BallisticEntry();
void Type30_FallFromTarget();
void Type30_JumpAndAttach();
void Type30_LatchAndRelease();
void Type30_LeapAtTarget();
void start_chase_rotated();
void tick_actor_60bd20_primary_four_flags(Enemy *t);
void tick_actor_60bd20_primary_four_resume(Enemy *t);
void tick_actor_60bd20_primary_four_secondary(Enemy *t);
void tick_actor_60bd20_primary_three(Enemy *t);
void tick_actor_60bd20_primary_three_recoil(Enemy *t);
void tick_actor_60bd20_secondary_one_motion0(Enemy *t);
void tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate(Enemy *t);
void tick_chase_turn();
void tick_fade_timer();
void tick_offset_start();
void tick_roam();
void tick_shrink_timer();
#ifdef VERSION_F2
void Enemy30_FallOtherWayStep();
void Enemy30_FallWithEffectsStep();
void func_005E1D20();
#endif

/* Movement. */
void (*D_006DACD0[9])(Enemy *t) = {
    (void (*)(Enemy *t))Type30_BallisticEntry, (void (*)(Enemy *t))tick_actor_60bd20_secondary_one_motion0,
    (void (*)(Enemy *t))tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate,
    (void (*)(Enemy *t))tick_roam, (void (*)(Enemy *t))start_chase_rotated, (void (*)(Enemy *t))Enemy30_ApproachStep,
    (void (*)(Enemy *t))tick_chase_turn, (void (*)(Enemy *t))Enemy30_TurnToTargetStep,
#ifdef VERSION_F2
    (void (*)(Enemy *t))func_005E1D20,
#else
    (void (*)(Enemy *t))func_005DB7E0,
#endif
};

/* Attacking. */
void (*D_006DACF8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Type30_LeapAtTarget, (void (*)(Enemy *t))Type30_LatchAndRelease,
    (void (*)(Enemy *t))Type30_JumpAndAttach,
};

/* Action 3. */
void (*D_006DAD08[3])(Enemy *t) = {
    (void (*)(Enemy *t))tick_actor_60bd20_primary_three, (void (*)(Enemy *t))tick_actor_60bd20_primary_three_recoil,
    (void (*)(Enemy *t))Type30_FallFromTarget,
};

#ifdef VERSION_F2
/* Death. */
void (*D_006DAD20[8])(Enemy *t) = {
    (void (*)(Enemy *t))tick_offset_start, (void (*)(Enemy *t))tick_actor_60bd20_primary_four_flags,
    (void (*)(Enemy *t))Enemy30_FallWithEffectsStep, (void (*)(Enemy *t))tick_shrink_timer,
    (void (*)(Enemy *t))tick_actor_60bd20_primary_four_secondary,
    (void (*)(Enemy *t))tick_actor_60bd20_primary_four_resume, (void (*)(Enemy *t))Enemy30_FallOtherWayStep,
    (void (*)(Enemy *t))tick_fade_timer,
};
#else
/* Death. */
void (*D_006DAD20[8])(Enemy *t) = {
    (void (*)(Enemy *t))tick_offset_start, (void (*)(Enemy *t))tick_actor_60bd20_primary_four_flags,
    (void (*)(Enemy *t))tick_actor_60bd20_primary_four_effect, (void (*)(Enemy *t))tick_shrink_timer,
    (void (*)(Enemy *t))tick_actor_60bd20_primary_four_secondary,
    (void (*)(Enemy *t))tick_actor_60bd20_primary_four_resume, (void (*)(Enemy *t))tick_actor_60bd20_primary_effect,
    (void (*)(Enemy *t))tick_fade_timer,
};
#endif

/* Updates the actor's contact, looks for a target in phases 4 to 7, shows it on its first frame, and runs the
   handler for its current phase.
   Both games. */
void dispatch_actor_60bd20_primary_one_target(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xB);
    if (t->act[1] >= 4 && t->act[1] < 8) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DACD0[t->act[1]](t);
}

/* Plays motion 0, counts down its wait, picks a random step when the wait runs out and reacts to a target.
   Both games. */
void tick_actor_60bd20_secondary_one_motion0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            s16 n = t->timer1 - 1;

            t->timer1 = n;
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
   random.
   Both games. */
void tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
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
   or the target is close.
   Both games. */
void Enemy30_ApproachStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->timer1 - 1;

        t->timer1 = n;
        if (n < 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else if (t->targetDist < 150.0f) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
    }
}

/* Starts motion 3, turns the actor toward its target each frame, and chooses its approach or contact state when
   the wait runs out or it faces the target.
   Both games. */
void Enemy30_TurnToTargetStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->timer1 - 1;

        t->timer1 = n;
        if (n < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
    }
}

/* Shows the actor on its first frame at its resource scale and runs the handler for its current phase.
   Both games. */
void Enemy30_Attack(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DACF8[t->act[1]](t);
}

/* Marks the actor's set, shows it on its first frame at its resource scale, and runs the handler for its current
   phase.
   Both games. */
void dispatch_actor_60bd20_primary_three(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DAD08[t->act[1]](t);
}

/* Starts a motion chosen by the actor's substate argument, then picks its next move from health, counters or
   target when the animation ends.
   Both games. */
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
   health when the animation ends.
   Both games. */
void tick_actor_60bd20_primary_three_recoil(Thing *t) {
    Thing *ref = (Enemy *)t->partner;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0xC);
        if (ref != NULL) {
            t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)ref->kind);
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

/* Shows the actor on its first frame and runs the handler for its current phase.
   Both games. */
void Enemy30_Die(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DAD20[t->act[1]](t);
}

/* Starts motion 0xF, turns the actor around and clears its counters, then returns it to primary state 1 when the
   animation ends.
   Both games. */
void tick_actor_60bd20_primary_four_flags(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0xF);
        t->rot[1] = t->rot[1] - 0x8000;
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
        }
        break;
    }
}

/* Starts motion 0x11, then hands the actor on to its health-based exit when the animation ends.
   Both games. */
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
   animation ends.
   Both games. */
void tick_actor_60bd20_primary_four_resume(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0x12);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        break;
    }
}

/* Sets the timers an enemy starts its action and step with: action 1 steps 1 to 7 and action 3 step 0; then picks
   the motion variant.
   Both games. */
void Enemy30_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 2:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 3:
        case 5:
        case 6:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 4:
            t->timer1 = (random_number(1) % 0x1E + 0x1E) / gFrameStep;
            break;
        case 7:
            t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
            break;
        }
        break;
    case 3:
        if (t->act[1] == 0) {
            t->timer1 = random_number(1) % 3;
        }
        break;
    }
    seed_actor_variant(t);
}
