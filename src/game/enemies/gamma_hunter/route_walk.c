/* BOTH GAMES | game > enemies > gamma hunter > route_walk.c */
/* Gamma hunter (type 23): walking or swimming along its route. */

#include "gamma_hunter_actions.h"

/* Walks or swims along the gamma hunter's route in motion 4 or 5 until its timer expires, a target comes in range, its
   water flag changes, or it touches a wall when the room has no routes.
   Both games. */
void GammaHunter_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 4, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
                Enemy_UpdateRouteGoal(t, 0, t->routeGroup);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartMoving(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            GammaHunter_ChooseAction(t);
        } else if ((t->motion == 4 && t->inWater != 0) || (t->motion == 5 && t->inWater == 0)) {
            t->act[2] = 0;
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            /* File 2 turns at the hunter's own turn speed, File 1 at 0xB6 a frame. */
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], VER(0xB6, t->turnSpeed));
            GammaHunter_CheckWaterEdge(t);
        } else if (t->wallFlags != 0) {
            GammaHunter_StartAction(t, 1, 2);
            return;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}
