/* BOTH GAMES | game > player > char_align_action30to_goal.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);

void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void InteractionJob_FinishForPlayer(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

#ifndef VERSION_F2
#define FINISH_F1_ACTION30(a) \
    do { \
        (a)->motionKind = 0; \
        (a)->unk548 &= ~1; \
        (a)->act[0] = 1; \
        (a)->act[1] = 0; \
        (a)->act[2] = 1; \
        (a)->act[3] = 0; \
        Char_SaveStart(a); \
        Char_StartMotion((a), 0x2050, 0.0f, 10.0f); \
        activate_actor_animation_track_banks(a); \
    } while (0)

#endif

/* Action 0x30: eases the character to its saved goal plus motion root travel, plays out the motion, and finishes.
   File 1 only. */
#ifdef VERSION_F1
void Char_AlignAction30ToGoal(DrawObjFull *a) {
    f32 delta[3];
    f32 total;

    a->moveFlags |= 0x1F;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        FINISH_F1_ACTION30(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->motionKind = 0x30;
        a->unk_D10 = 1;
        Char_SaveStart(a);
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        a->moveStart[0] = a->standPos[0];
        a->moveStart[2] = a->standPos[2];
        a->moveStart[1] = a->pos[1];
        *(u16 *)&a->moveHeading = a->standHeading;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006D5970, 0.0f, 10.0f);
        *(StepVec3Val *)a->moveSum = *(StepVec3Val *)a->pos;
        *(s16 *)a->unkC4E = a->rot[1];
        a->timer3 = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14;
        flCalcTransVelocity(0.0f, 20.0f, delta, ((FlBone **)((Slot1468 *)a->model)->blockTable)[1]);
        flvecRotY(delta, D_00239D30 * (f32)(s32)*(u16 *)&a->moveHeading / 65536.0f);
        ((Vec3 *)a->moveStart)->x += ((Vec3 *)delta)->x;
        ((Vec3 *)a->moveStart)->y += ((Vec3 *)delta)->y;
        ((Vec3 *)a->moveStart)->z += ((Vec3 *)delta)->z;
        break;
    case 2:
        if (a->timer3 != 0) {
            total = (gOptionsHalfRate[0] != 0) ? 0xA : 0x14;
            a->timer3--;
            interpolate_position_smooth(a->pos, a->moveSum, a->moveStart, total - (f32)a->timer3, total);
            Angle_Ease(&a->rot[1], (s16 *)a->unkC4E, &a->moveHeading, total - (f32)a->timer3, total);
            a->rootMove[0] = 0.0f;
            a->rootMove[1] = 0.0f;
            a->rootMove[2] = 0.0f;
            if (a->timer3 == 0) {
                *(StepVec3Val *)a->pos = *(StepVec3Val *)a->moveStart;
                a->rot[1] = a->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        InteractionJob_FinishForPlayer(a);
        FINISH_F1_ACTION30(a);
        break;
    }
}
#endif
