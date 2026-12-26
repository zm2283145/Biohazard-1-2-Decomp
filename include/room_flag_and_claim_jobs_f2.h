/* FILE 2 ONLY | include > room_flag_and_claim_jobs_f2.h */
#ifndef ROOM_FLAG_AND_CLAIM_JOBS_F2_H
#define ROOM_FLAG_AND_CLAIM_JOBS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "game.h"
#include "job.h"
#include "thing.h"
#include "actor_f2.h"
#include "effect.h"

/* A word of a player's row (0x1100 bytes). */
typedef struct {
    u32 v;
    u8 unk4[0x10FC];
} PlayerRowWord;

/* A byte of a player's row (0x1100 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x10FF];
} PlayerRowByte;

/* A byte of a room camera's row (0x198 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x197];
} CameraRowUse;

extern DrawObjFull gPlayers[];
extern u16 gOptionsScenario[];
extern u32 gEventFlags[];
extern s32 D_00751070[];    /* by number: its event flag */
extern u32 gVirusMax[];
extern PlayerRowWord D_47C8E8[];
extern PlayerRowByte D_47C804[];
extern u8 D_4912BE[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern CameraRowUse D_003AEF84[];
extern RoomModelsShown D_00470090;
extern void (*D_006D66F0[])(Job *j);    /* by scenario */
extern u8 D_00491359[];
extern u32 D_0048AD10[];
extern s32 gScriptCounters[];
extern PlayerRowByte D_47C8E0[];

u16 random_number(s32 n);
s32 Char_StartDowned();
void EvFlag_PutAsOurs();
void Job_Clear();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void Actor_QueueReaction();
void set_control_gate_4bae8d();
void reset_screen_load_flags_and_reload();
u8 resolve_resource_byte_id_table32(u8 id);
void *create_callback_task();
void Task_StepModelRiseB();
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate();
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 test_selected_player_BA0_mask20000();
void request_or_release_timed_claim_slot_using_local_session_owner();
s32 classify_timed_claim_slot_against_local();

void Job_RollThreeDigitCode(Job *j);
void Job_RollFlagByDifficulty(Job *j);
void Job_HoldCameraForTime(Job *j);
void Job_SwapRoomModels(Job *j);
void Job_ClaimSpot(Job *j);
void Job_EndPlayerByScript(Job *j);

#endif
