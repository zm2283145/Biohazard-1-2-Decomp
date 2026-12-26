// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > task_step_model_by_two_curves_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A part of a room of File 2 that moves two ways at once. */

#include "common.h"
#include "task_step_model_by_two_curves_f2.h"

/* Adds a rise to a height.
   match: a step of its own keeps the order of the two.
   File 2 only. */
static inline f32 add_height(f32 height, f32 rise) {
    return height + rise;
}

/* Moves a part of the room along two curves, one across and one up, in the direction the part faces; at the end it
   writes the part back and frees the task.
   File 2 only. */
void Task_StepModelByTwoCurves(struct TwoCurveTask *t) {
    s8 i;
    RoomModelMats *base = &D_00470090;
    ModelCurveKey *key;
    f32 x;
    f32 y;
    f32 v[3];
    f32 out[3];

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Mat44 *)t->pose = base->at[t->slot];
        bind_model_slot_to_pose(t->slot, (Mat44 *)t->pose);
        request_bank2_sound_remapped(NULL, 0x70);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A5EC[t->key];
            x = (key[1].value - key[0].value) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].value;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            key = &D_0024A5E8[t->sideKey];
            y = (key[1].value - key[0].value) * (f32)(t->sideTime - key[0].frame) /
                (f32)(key[1].frame - key[0].frame);
            y += key[0].value;
            t->sideTime = t->sideTime + 1; /* match: not written as ++ */
            if (key[1].frame <= t->sideTime) {
                t->sideKey++;
            }
            v[0] = x;
            v[1] = y;
            v[2] = 0.0f;
            flvecApplyMat33(out, v, t->pose);
            t->pose[12] = add_height(base->at[t->slot].m[3][0], out[0]);
            t->pose[13] = add_height(base->at[t->slot].m[3][1], out[1]);
            t->pose[14] = add_height(base->at[t->slot].m[3][2], out[2]);
            t->pose[15] = base->at[t->slot].m[3][3];
        }
        break;
    case 2:
        Model_ClearSlotFlag(t->slot);
        base->at[t->slot] = *(Mat44 *)t->pose;
        Task_Free(t);
        break;
    }
}
