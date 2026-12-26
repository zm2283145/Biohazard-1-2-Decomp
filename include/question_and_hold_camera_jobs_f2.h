/* FILE 2 ONLY | include > question_and_hold_camera_jobs_f2.h */
#ifndef QUESTION_AND_HOLD_CAMERA_JOBS_F2_H
#define QUESTION_AND_HOLD_CAMERA_JOBS_F2_H

#include "common.h"
#include "game.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

typedef struct {
    u8 unk0[5];
    u8 current;         /* 0x05 */
    s16 forcedTime;     /* 0x06 */
    u8 unk8[8];
} RoomCamsNow;

extern DrawObjFull gPlayers[];
extern u32 gEventFlags[];
extern PlayerByte D_47C804[];
extern PlayerWord D_47C8E8[];
extern s8 D_00491359[];
extern CameraByte D_003AEF84[];
extern u8 gRoomCamerasCurrent[];
extern RoomCamsNow gRoomCameras;
extern s16 D_003AEF56[];
extern u32 D_0048ACD0[];
extern u8 gGamePlayerNo[];

s32 test_selected_player_BA0_mask20000(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Job_Clear();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void display_indexed_task_message_without_extra_parameter_candidate();
void initialize_confirmation_selection_and_register_draw_callback_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void display_indexed_task_message_and_two_confirmation_strings_candidate();
void set_or_clear_auxiliary_spk_bit();

void Job_AskThenShowTwoCameras(Job *j);
void Job_HoldPlayerWithCamera(Job *j);

#endif
