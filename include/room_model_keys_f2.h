/* FILE 2 ONLY | include > room_model_keys_f2.h */
#ifndef ROOM_MODEL_KEYS_F2_H
#define ROOM_MODEL_KEYS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "vu0.h"

extern u8 gOptionsHalfRate[];
extern RoomModelMats D_00470090;
extern SwayKey *D_0024A624;
extern SwayKey *D_0024A3B0;

void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank2_sound_remapped();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Task_Free();
void bind_model_slot_to_external_pose_and_copy_current_pose();
void unbind_model_slot_and_clear_external_pose_pointer();

void animate_y_translation_child_and_set_selector_scenario_flag_candidate(SwayTask *t);
void ModelTask_TurnByKeys(SwayTask *t);

#endif
