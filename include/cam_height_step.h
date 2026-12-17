#ifndef CAM_HEIGHT_STEP_H
#define CAM_HEIGHT_STEP_H

/* Keyframe types, data declarations, and prototype for Task_StepCamHeightCurve in not_sorted_yet_4.c. */

#include "common.h"

typedef struct {
    f32 val;
    s32 frame;
} CamHeightKey;

typedef struct {
    u8 pad0[4];
    u8 bank;
    u8 pad5[3];
    u8 step;
    u8 pad9[3];
    s16 frame;
    s16 keyIdx;
    s16 age;
    s16 maxAge;
    u8 pad14[0x70 - 0x14];
    f32 scale;
} CamHeightTask;

extern CamHeightKey *D_0023A91C[2];
extern f32 D_00306338[];

void Task_StepCamHeightCurve(void *taskIn);

#endif
