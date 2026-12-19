/* BOTH GAMES | game > enemies > alpha hunter > glide.c */
/* Gliding an Alpha Hunter to a received network transform over 20 steps. */

#include "alpha_hunter_actions.h"

#ifdef VERSION_F2
#define HUNTER_SWITCH_MOTION AlphaHunter_ChangeMotionF2
#else
#define HUNTER_SWITCH_MOTION AlphaHunter_ChangeMotion
#endif

/* Glides the actor to its stored position and yaw over 20 frames with motion 1 or 3, then restores its saved action and
   timers.
   File 1 only. */
#ifdef VERSION_F1
void AlphaHunter_GlideToSentPose(GlideActor *a) {
    a->moveKind = 5;
    a->gliding = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->steps = 20;
        a->stepPos[0] /= a->steps;
        a->stepPos[1] /= a->steps;
        a->stepPos[2] /= a->steps;
        a->stepYaw /= a->steps;
        if (a->useRun != 0) {
            HUNTER_SWITCH_MOTION((Thing *)a, 3);
            activate_actor_animation_track_banks((DrawObjFull *)a);
        } else {
            HUNTER_SWITCH_MOTION((Thing *)a, 1);
            activate_actor_animation_track_banks((DrawObjFull *)a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)a, 1.0f);
        func_003404F0(a->pos, a->stepPos, a->pos);
        a->rot[1] += a->stepYaw;
        if (--a->steps <= 0) {
            *(Vec3 *)a->pos = a->savedPos;
            a->rot[1] = a->savedYaw;
            a->act[0] = a->savedAct[0];
            a->act[1] = a->savedAct[1];
            a->act[2] = a->savedAct[2];
            a->act[3] = a->savedAct[3];
            a->waitA = a->savedWaitA;
            a->waitB = a->savedWaitB;
        }
        break;
    }
}
#endif
