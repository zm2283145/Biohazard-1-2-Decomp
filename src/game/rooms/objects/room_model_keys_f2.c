// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > room_model_keys_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's tasks that move a model of a room by a table of keys. */

#include "common.h"
#include "room_model_keys_f2.h"

/* Moves a model of the room up and down by a table of keys, with a sound at both ends, and sets a flag of the player.
   Job_CreateResourceCallback hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void animate_y_translation_child_and_set_selector_scenario_flag_candidate(SwayTask *t) {
    s8 n;
    RoomModelMats *room = &D_00470090;
    SwayKey *k;
    f32 y;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->timer0 = 0;
        t->timer1 = 0;
        t->mtx = room->at[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->mtx);
        request_bank2_sound_remapped(NULL, 0x14);
        break;
    case 1:
        for (n = 0; n < gOptionsHalfRate[0] + 1; n++) {
            k = &D_0024A624[t->timer1];
            y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
            y += k[0].y;
            t->timer0++;
            if (k[1].frame <= t->timer0) {
                k++;
                t->timer1++;
            }
            if (k[1].frame < 0) {
                t->act[0]++;
                PlayerFlag_Put(0x17, 1, 0);
                request_bank2_sound_remapped(NULL, 0x15);
            }
            t->mtx.m[3][0] = room->at[t->slot].m[3][0];
            t->mtx.m[3][1] = room->at[t->slot].m[3][1] + y;
            t->mtx.m[3][2] = room->at[t->slot].m[3][2];
            t->mtx.m[3][3] = room->at[t->slot].m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        room->at[t->slot] = t->mtx;
        Task_Free(t);
        break;
    }
}
#endif

/* Turns a model of the room by a table of keys, with a sound as it starts.
   Job_ShowModelsTurnAndMove hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ModelTask_TurnByKeys(SwayTask *t) {
    s8 n;
    RoomModelMats *room = &D_00470090;
    SwayKey *k;
    f32 y;
    Mat44 turn;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->timer0 = 0;
        t->timer1 = 0;
        t->mtx = room->at[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->mtx);
        request_bank2_sound_remapped(NULL, 0xC);
        break;
    case 1:
        for (n = 0; n < gOptionsHalfRate[0] + 1; n++) {
            k = &D_0024A3B0[t->timer1];
            y = (k[1].y - k[0].y) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
            y += k[0].y;
            t->timer0++;
            if (k[1].frame <= t->timer0) {
                k++;
                t->timer1++;
            }
            if (k[1].frame < 0) {
                t->act[0]++;
            }
            func_00340310(0, (u16)flConvertRtoS(y), 0, &turn);
            flmatMul33(&t->mtx, &room->at[t->slot], &turn);
            t->mtx.m[3][0] = room->at[t->slot].m[3][0];
            t->mtx.m[3][1] = room->at[t->slot].m[3][1];
            t->mtx.m[3][2] = room->at[t->slot].m[3][2];
            t->mtx.m[3][3] = room->at[t->slot].m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        room->at[t->slot] = t->mtx;
        Task_Free(t);
        break;
    }
}
