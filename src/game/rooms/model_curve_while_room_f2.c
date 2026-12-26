// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > model_curve_while_room_f2.c */
#define UPSTREAM_F2_PORT 1
/* A model of the room that moves by curves, for File 2. */

#include "common.h"
#include "model_curve_while_room_f2.h"

/* Moves a model of the room by the ten curves of its row in the room's file (three angles, a place and a sound), and
   puts it back where that is asked for. It ends early when the room's step is no longer 4.
   @bug: the matrix is set, and the time goes on, once for each curve instead of once a frame.
   Runs as entry 1 of the table that resolve_scenario_callback_pointer reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ModelTask_MoveByCurvesHere(CurveTask *t) {
    f32 rot[16];
    f32 value[10];
    CurveChannel *chan;
    ModelCurveKey *key;
    CurveFile *file;
    s32 ch;
    s8 finished;

    finished = 0;
    ClearBytes(value, sizeof(value));
    if (D_003B31F5[0] != 4) {
        t->step = t->step == 0 ? 3 : 2;
    }
    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
        file = (CurveFile *)&D_00313814[0][0x8000];
        t->slot = ((u8 *)file->slots)[t->model];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->mat);
        t->channels = (CurveChannel *)((u8 *)file + ((s32 *)file->sets)[t->set]);
        *(RoomPose *)t->mat = D_00470BB0[t->slot];
    case 1:
        chan = t->channels;
        for (ch = 0; ch < 10; ch++, chan++) {
            if (chan->keyOffset == 0) {
                finished++;
                continue;
            }
            key = (ModelCurveKey *)(chan->keyOffset + (u32)(D_00313814[0] + 0x8000));
            for (;;) {
                if (key[1].frame == -1) {
                    break;
                }
                if (key[1].frame > t->frame) {
                    break;
                }
                key++;
            }
            if (key[1].frame == -1) {
                value[ch] = key->value;
                finished++;
            } else {
                f32 y = (key[1].value - key->value) * (f32)(t->frame - key->frame) / (f32)(key[1].frame - key->frame);

                y += key->value;
                value[ch] = y;
            }
            if (ch == 9 && t->frame == key->frame) {
                request_bank2_sound_remapped(&t->mat[12], (s32)value[9]);
            }
            t->frame++;
            flmatInit(rot);
            flmatSetYXZ33(rot, value[0], value[1], value[2]);
            flmatInit(t->mat);
            flmatMul33(t->mat, rot, &D_00470090.at[t->slot]);
            t->mat[12] = D_00470090.at[t->slot].m[3][0] + value[3];
            t->mat[13] = D_00470090.at[t->slot].m[3][1] + value[4];
            t->mat[14] = D_00470090.at[t->slot].m[3][2] + value[5];
            t->mat[15] = D_00470090.at[t->slot].m[3][3];
            if (finished == 10) {
                t->step = 2;
            }
        }
        break;
    case 2:
        if (t->channels[0].unk4 != 0) {
            D_00470BB0[t->slot] = *(RoomPose *)t->mat;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
    case 3:
        Task_Free(t);
        break;
    }
}
