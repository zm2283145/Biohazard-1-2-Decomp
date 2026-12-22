/* BOTH GAMES | game > enemies > scissortail > route_walk.c */
/* Scissortail (type 36): walking along its route. */

#include "scissortail.h"

#ifdef VERSION_F2
/* File 2's scissortail has its own routines for these three steps. */
s32 func_00630940(Thing *t);
void reroll_actor_step(Thing *t);
void func_0062FA30(Thing *t);
#define select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase reroll_actor_step
#define Scissortail_TurnFromWallAhead func_0062FA30
#endif

/* Walks along the scissortail's route in motion 8, steering toward the next route node or switching to step 3 on a wall
   when routes are absent, until its timer expires or it spots a target.
   Both games. */
void Scissortail_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 2) {
                Enemy_UpdateRouteGoal(t, 0, t->routeGroup);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
#ifdef VERSION_F2
        /* File 2's scissortail looks for a target with its own check. */
        } else if (func_00630940(t)) {
#else
        } else if (Thing_PickTarget(t, 0xFA)) {
#endif
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else {
            if (gNavNodeCount > 0) {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
                t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], 0xB6);
            } else if (t->wallFlags != 0) {
                Scissortail_SetAction(t, 1, 3);
                return;
            }
            Scissortail_TurnFromWallAhead(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}
