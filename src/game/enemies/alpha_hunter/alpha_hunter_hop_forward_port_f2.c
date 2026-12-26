/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_hop_forward_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Action 1, step 6. */

#include "alpha_hunter_hop_forward_decls.h"

/* Action 1, step 6. A hop: plays the take-off (motion 4), leaves the ground on its frame 18 moving 20 game units a
   frame along its heading and 32 up, falls (3.2 game units a frame are taken off the rising speed each frame, the
   word D_00239E3C) until it lands, plays the landing (motion 5) and chooses what to do next. Nothing can hit it from
   take-off until it lands.
   Runs every frame it is in action 1 (AlphaHunter_RunMoveAction), step 6.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_HopForward(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionF2)(t, 4);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 1:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++; /* on to the next piece */
            t->unkCC = 20.0f * func_003400C0(t->rot[1]);
            t->unkD0 = 32.0f;
            t->unkD4 = 20.0f * func_00340100(t->rot[1]);
            t->noFloor = 1; /* it is not put on the floor */
        }
        break;
    case 2:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        /* In the air: its body turn (a quaternion, four numbers for a turn) comes from the hunters' shared pose,
           with nothing left over to blend. */
        t->postureQuat = *D_006F4CD8[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
#ifdef VERSION_F2
        if (t->layers[0].frame < 30.0f) {
            t->noHitTimer = 0xFF;
        }
#endif
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *D_006F4CD8[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floorY;
            t->noFloor = 0;
            VER_LABEL(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionNoBlendF2)(t, 5);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}
