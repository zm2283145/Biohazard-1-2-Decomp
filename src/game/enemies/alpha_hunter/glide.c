/* BOTH GAMES | game > enemies > alpha hunter > glide.c */
/* Gliding an Alpha Hunter to a received network transform over 20 steps. */

#include "alpha_hunter.h"

#ifdef VERSION_F2
#define HUNTER_SWITCH_MOTION switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30
#else
#define HUNTER_SWITCH_MOTION switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0
#endif

/* Glides the actor to its stored position and yaw over 20 frames with motion 1 or 3, then restores its saved action and
   timers. */
void glide_actor_with_received_transform(GlideActor *a) {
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
