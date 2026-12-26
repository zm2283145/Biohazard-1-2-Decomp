/* FILE 2 ONLY | include > camera_shake_by_keys_f2.h */
#ifndef CAMERA_SHAKE_BY_KEYS_F2_H
#define CAMERA_SHAKE_BY_KEYS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* A key of a shake: from how much to how much, in which frames. */
typedef struct {
    f32 a;              /* 0x00 */
    s32 from;           /* 0x04 */
    f32 b;              /* 0x08 */
    s32 to;             /* 0x0C */
    s32 unk10;
    s32 next;           /* 0x14 */
} ShakeKey;

extern u8 D_3B31F7[];
extern f32 D_31354C[];
extern f32 D_313558[];
extern u8 D_3B31F5[];
extern ShakeKey *D_24980C[2];

s32 Task_Free();

void Task_ShakeCameraByKeys(ActorF2 *t);

#endif
