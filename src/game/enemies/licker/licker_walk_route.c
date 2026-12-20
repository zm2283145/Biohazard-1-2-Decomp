/* BOTH GAMES | game > enemies > licker > licker_walk_route.c */
/* Licker (type 0): action 1, step 1, the walk along its route (Licker_WalkRouteStep). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "game.h"
#include "options.h"
#include "vu0.h"

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
s8 func_005FE090(Thing *t);   /* File 2's version of the steering below */
#endif

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

extern SpeedRow gEnemySpeeds[];
void activate_actor_animation_track_banks(Thing *t);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion,
                                                                                     f32 start);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Licker_PickIdleStep(Thing *t);
void Licker_ReactToTarget(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);
s16 func_346C50(f32 *from, f32 *to);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Licker_LeaveRestingPoseStep(Thing *t);

/* Action 1, step 1. Walks along the route points (motion 6), steering clear of edges and walls, until its wait is
   over or it sees a target. File 2 steers with its own routine, and not in the frame it reacts to a target.
   Both games. */
void Licker_WalkRouteStep(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
            Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
        } else {
            Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        }
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames < 0) {
            Licker_PickIdleStep(t);
        } else {
            if (Thing_PickTarget(t, 250) != 0) {
                Licker_ReactToTarget(t);
            }
#ifdef VERSION_F2
            /* File 2 does not steer in the frame it reacts to a target */
            else if (func_005FE090(t) == 0) {
#else
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(t) == 0) {
#endif
                Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
                t->rot[1] += S16_ClampAbs(func_346C50(t->pos, (f32 *)t->unkC44) - t->rot[1], t->turnSpeed);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
