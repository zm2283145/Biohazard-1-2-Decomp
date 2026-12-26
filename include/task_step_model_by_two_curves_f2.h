#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > task_step_model_by_two_curves_f2.h */
#ifndef TASK_STEP_MODEL_BY_TWO_CURVES_F2_H
#define TASK_STEP_MODEL_BY_TWO_CURVES_F2_H

#include "row_views_f2.h"
#include "vu0.h"
#include "model_curve_key.h"

/* The task: the part it moves, and where it is on both curves. */
typedef struct TwoCurveTask {
    u8 unk0[6];
    u8 slot;            /* 0x06: which part of the room */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 time;           /* 0x0C: frames on the curve across */
    s16 key;            /* 0x0E: its point */
    s16 sideTime;       /* 0x10: frames on the curve up */
    s16 sideKey;        /* 0x12: its point */
    u8 unk14[0x30 - 0x14];
    f32 pose[16];       /* 0x30: the part's place and turn */
} TwoCurveTask;

extern RoomModelMats D_00470090;
extern u8 gOptionsHalfRate[];
extern ModelCurveKey *D_0024A5EC;   /* the curve across */
extern ModelCurveKey *D_0024A5E8;   /* the curve up */

void bind_model_slot_to_pose(u8 slot, Mat44 *pose);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void Model_ClearSlotFlag();
s32 Task_Free(void *t);

void Task_StepModelByTwoCurves(struct TwoCurveTask *t);

#endif
#endif
