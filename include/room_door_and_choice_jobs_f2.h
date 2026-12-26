/* FILE 2 ONLY | include > room_door_and_choice_jobs_f2.h */
#ifndef ROOM_DOOR_AND_CHOICE_JOBS_F2_H
#define ROOM_DOOR_AND_CHOICE_JOBS_F2_H

#include "common.h"
#include "game.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* A model of the room that turns with a switch. */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 flag;            /* 0x05 */
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    u8 unkE[0x22];
    Mat44 mtx;          /* 0x30 */
} TurningModel;

/* The work memory of the room, as far as its models. */
typedef struct {
    u8 unk0[0x8004];
    u8 *models;
} ScreenMem8;

extern DrawObjFull gPlayers[];
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern s16 D_004776E0[][0x20];
extern u32 gEventFlags[];
extern PlayerByte D_47C804[];
extern PlayerWord D_47C8E8[];
extern s8 D_00491359[];
extern CameraByte D_003AEF84[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern u32 D_0048ACD0[];
extern ScreenMem8 *D_003065F4[];
extern Mat44 D_00470BB0[];
extern Vec3 D_0074E448;    /* where the sound comes from */
extern Vec3 D_0074E458;    /* where the sound comes from */
extern Vec3 D_0074E468;    /* where the fragments come from */
extern Vec3 D_0074E478;    /* where the dust comes from */

void *Effect_SpawnWithCounter();
s32 test_selected_player_BA0_mask20000(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank2_sound_remapped();
void Job_Clear();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void display_indexed_task_message_without_extra_parameter_candidate();
s32 is_session_offline();
void request_or_release_timed_claim_slot_using_local_session_owner();
s32 classify_timed_claim_slot_against_local();
void bind_model_slot_to_external_pose_and_copy_current_pose();
void RoomPart_TurnByTimer();
void initialize_confirmation_selection_and_register_draw_callback_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void display_indexed_task_message_and_two_confirmation_strings_candidate();
void func_005B2C80(f32 *pos, f32 scale, s32 turn, s32 kind, s32 on);

void Job_ShowDoorDamage(Job *j);
void Job_AskToSetFlag(Job *j);
void Job_AskAndClaim(Job *j);
void Job_AskWithCamera(Job *j);
void Job_ShowCameraUntilFlag(Job *j);
void Room_TurnModelByFlag(TurningModel *t);

#endif
