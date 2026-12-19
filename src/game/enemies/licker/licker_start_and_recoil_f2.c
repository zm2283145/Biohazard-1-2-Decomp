/* FILE 2 ONLY | game > enemies > licker > licker_start_and_recoil_f2.c */
/* Licker (type 0), File 2's own versions of: walking onto the ceiling, the falling recoil, lying down, going on after a
   hit and starting the first motion. File 1's are in licker.c and licker_choose_and_start.c. */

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

void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void func_0057CC60(Thing *t, s32 motion, f32 start, f32 blend);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
void activate_actor_animation_track_banks(Thing *t);
extern Vec3 gEnemySpeedsColumn1[];
void Licker_PickIdleStep(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChooseNextAction(Thing *t);

/* Action 1, step 14. Walks on (motion 7) until it has reached the ceiling, then idles.
   File 2 only. */
void Licker_WalkOntoCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->posture == 2) {
            Licker_PickIdleStep(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[t->speedRow].x);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 3, step 2. Plays the falling recoil (motion 0x23), then goes down (action 4).
   File 2 only. */
void Licker_RecoilFallStep(Thing *t) {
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

/* Action 4, step 4. Plays motion 0x2D (settling on the floor), then lies there (step 7) or is dead (step 6), by its
   health.
   File 2 only. */
void Licker_LieDownStep(Thing *t) {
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

/* Goes on after a hit. Without health, or when the knock-down is 1000, it goes down (action 4, step 4); after
   motion 0x21 it crouches (action 1, step 10); else it picks its next action.
   File 2 only. */
void Licker_AfterHitStep(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 4);
    } else if (t->motion == 0x21) {
        transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 1, 0xA);
    } else {
        Licker_ChooseNextAction(t);
    }
}

/* Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else
   motion 0.
   File 2 only. */
void Licker_StartFirstMotion(Thing *t) {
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
