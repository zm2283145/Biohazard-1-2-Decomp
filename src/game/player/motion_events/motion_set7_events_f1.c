/* FILE 1 ONLY | game > player > motion events > motion_set7_events_f1.c */
/* The sounds and effects of motion set 7 (case 7 of dispatch_actor_ce_effect). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "room.h"
#include "job.h"
#include "message.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 padB[0x1E4 - 0xB];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[CHR(0xBCD) - CHR(0x264)];
    u8 unkBCD;                  /* 0xBCD */
    u8 padBCE[CHR(0xCE2) - CHR(0xBCE)];
    u8 unkCE2;                  /* 0xCE2 */
    u8 padCE3[0xF78 - 0xCE3];
    s32 unkF78;                 /* 0xF78 */
    u8 padF7C[0xF80 - 0xF7C];
    s32 unkF80;                 /* 0xF80 */
} MotionActor;

void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);

/* Requests the footsteps, sounds and effects of the actor's motions as their listed frames pass.
   File 1 only. */
void MotionEvents_Set7(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 0x65:
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x56, t, 0, speed);
        MotEvent_Footstep(0x7E, t, 0, speed);
        MotEvent_Effect(0x2E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x56, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7E, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x84, t, 0, speed);
        MotEvent_Footstep(0xB4, t, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x84, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB4, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, t, 1, speed);
        MotEvent_Footstep(0x34, t, 1, speed);
        MotEvent_Sound(0x3A, t, 2, 8, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x12C:
        MotEvent_Footstep(0xE, t, 0, speed);
        MotEvent_Footstep(0x2A, t, 0, speed);
        MotEvent_Footstep(0x34, t, 0, speed);
        break;
    }
}
