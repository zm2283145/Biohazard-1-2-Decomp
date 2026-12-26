#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > room_model_and_choice_jobs_f2.h */
#ifndef ROOM_MODEL_AND_CHOICE_JOBS_F2_H
#define ROOM_MODEL_AND_CHOICE_JOBS_F2_H

#include "common.h"
#include "model_slot_curve.h"
#include "game.h"
#include "job.h"
#include "row_views_f2.h"
#include "effect.h"

/* What a job with a task and a timer keeps after its arguments. */
typedef struct {
    s32 unk0;
    s32 last;           /* 0x04 */
    s32 model;          /* 0x08 */
    s32 room;           /* 0x0C */
    s32 slot;           /* 0x10 */
    s32 unk14;
    TurnTask *task;     /* 0x18 */
    u8 unk1C[0xC];
    u8 count;           /* 0x28 */
    u8 unk29;
} TaskTimerWork;

/* Two bytes copied together. */
typedef struct {
    u8 v[2];
} BytePair;

/* How many times to wait, by difficulty and roll. */
typedef struct {
    u16 v[24];
} WaitTable;

/* What the job keeps after its arguments: its two tasks. */
typedef struct {
    s32 flag;           /* 0x00 */
    s32 unk4;
    s32 msg;            /* 0x08 */
    s32 step;           /* 0x0C */
    s32 unk10;
    s32 unk14;
    s32 unk18;
    TurnTask *task[2];  /* 0x1C */
    u8 tasks;           /* 0x24 */
    u8 unk25;
    u16 last;           /* 0x26 */
    u16 count;          /* 0x28 */
} PairWork;

extern DrawObjFull gPlayers[];
extern s16 D_004776E0[][0x20];
extern u32 gEventFlags[];
extern PlayerByte D_47C804[];
extern PlayerWord D_47C8E8[];
extern s8 D_00491359[];
extern CameraByte gRoomCameraUse[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
extern u32 D_48FE70[];
extern Vec3 D_007178B0[];    /* where the dust is */
extern s32 D_007178E0[];    /* the sound of its end */
extern s32 D_007178F0[];    /* the sound of a blow */
extern WaitTable D_0074DFF0;
extern BytePair D_0024A390;
extern u8 gGameDifficulty[];
extern Vec3 D_0074DF40[];    /* where the dust is */
extern s16 D_0074DFC0[];    /* which way it goes */
extern u8 D_0074DFD8[];    /* its kind */
extern u8 D_4912BE[];

u16 random_number(s32 n);
s32 Player_IsBusyOrFlagged(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank2_sound_remapped();
void TimedText_ShowMode0();
void Job_Clear();
void Camera_ForceRoomCamera(u8 n, u16 v);
void Prompt_ShowMessage();
void *create_callback_task();
u8 resolve_resource_byte_id_table32(u8 id);
void Prompt_StartChoice();
s8 Prompt_StepChoice();
void Prompt_ShowMessageAndConfirm();
void Door_SpawnSplinters(f32 *pos, f32 scale, s32 turn, s32 kind, s32 on);
void Task_StepModelRiseA();
void ModelSlot_RaiseAlongCurve();

void Job_ShowDoorBlows(Job *j);
void Job_ShowDoorBlowsB(Job *j);
void Job_RaiseModelWithPrompt(Job *j);
void Job_RaiseModelWithCamera(Job *j);
void Job_TurnTwoModelsUntilRoll(Job *j);
void Job_ShowCameraWithTwoSounds(Job *j);
void Job_ShowCameraForASecond(Job *j);
void Job_AskWithCameraOnce(Job *j);
void Job_AskWithCameraAndLine(Job *j);

#endif
#else
/* FILE 2 ONLY | include > room_model_and_choice_jobs_f2.h */
#ifndef ROOM_MODEL_AND_CHOICE_JOBS_F2_H
#define ROOM_MODEL_AND_CHOICE_JOBS_F2_H

#include "common.h"
#include "model_slot_curve.h"
#include "game.h"
#include "job.h"
#include "row_views_f2.h"
#include "effect.h"

/* What a job with a task and a timer keeps after its arguments. */
typedef struct {
    s32 unk0;
    s32 last;           /* 0x04 */
    s32 model;          /* 0x08 */
    s32 room;           /* 0x0C */
    s32 slot;           /* 0x10 */
    s32 unk14;
    TurnTask *task;     /* 0x18 */
    u8 unk1C[0xC];
    u8 count;           /* 0x28 */
    u8 unk29;
} TaskTimerWork;

/* Two bytes copied together. */
typedef struct {
    u8 v[2];
} BytePair;

/* How many times to wait, by difficulty and roll. */
typedef struct {
    u16 v[24];
} WaitTable;

/* What the job keeps after its arguments: its two tasks. */
typedef struct {
    s32 flag;           /* 0x00 */
    s32 unk4;
    s32 msg;            /* 0x08 */
    s32 step;           /* 0x0C */
    s32 unk10;
    s32 unk14;
    s32 unk18;
    TurnTask *task[2];  /* 0x1C */
    u8 tasks;           /* 0x24 */
    u8 unk25;
    u16 last;           /* 0x26 */
    u16 count;          /* 0x28 */
} PairWork;

extern DrawObjFull gPlayers[];
extern s16 D_004776E0[][0x20];
extern u32 gEventFlags[];
extern PlayerByte D_47C804[];
extern PlayerWord D_47C8E8[];
extern s8 D_00491359[];
extern CameraByte D_003AEF84[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern u32 D_48FE70[];
extern Vec3 D_007178B0[];    /* where the dust is */
extern s32 D_007178E0[];    /* the sound of its end */
extern s32 D_007178F0[];    /* the sound of a blow */
extern WaitTable D_0074DFF0;
extern BytePair D_0024A390;
extern u8 gGameDifficulty[];
extern Vec3 D_0074DF40[];    /* where the dust is */
extern s16 D_0074DFC0[];    /* which way it goes */
extern u8 D_0074DFD8[];    /* its kind */
extern u8 D_4912BE[];

u16 random_number(s32 n);
s32 test_selected_player_BA0_mask20000(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void request_bank2_sound_remapped();
void TimedText_ShowMode0();
void Job_Clear();
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void display_indexed_task_message_without_extra_parameter_candidate();
void *create_callback_task();
u8 resolve_resource_byte_id_table32(u8 id);
void initialize_confirmation_selection_and_register_draw_callback_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void display_indexed_task_message_and_two_confirmation_strings_candidate();
void func_005B2C80(f32 *pos, f32 scale, s32 turn, s32 kind, s32 on);
void Task_StepModelRiseA();
void ModelSlot_RaiseAlongCurve();

void Job_ShowDoorBlows(Job *j);
void Job_ShowDoorBlowsB(Job *j);
void Job_RaiseModelWithPrompt(Job *j);
void Job_RaiseModelWithCamera(Job *j);
void Job_TurnTwoModelsUntilRoll(Job *j);
void Job_ShowCameraWithTwoSounds(Job *j);
void Job_ShowCameraForASecond(Job *j);
void Job_AskWithCameraOnce(Job *j);
void Job_AskWithCameraAndLine(Job *j);

#endif
#endif
