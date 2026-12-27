/* FILE 2 ONLY | include > scenario_flag_jobs_f2.h */
#ifndef SCENARIO_FLAG_JOBS_F2_H
#define SCENARIO_FLAG_JOBS_F2_H

#include "common.h"
#include "vu0.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* A row of a table of places (12 bytes), as far as its number. */
typedef struct {
    s16 a;
    u8 unk2[10];
} PlaceNumberRow;

/* A job that asks whether to throw a switch. */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 wait;           /* 0x0C */
    u8 unkE[0x52];
    s32 claim;          /* 0x60 */
    u32 flag;           /* 0x64 */
    u32 busy;           /* 0x68 */
    s32 camera;         /* 0x6C */
    s32 msg;            /* 0x70 */
} FlagSwitchJob;

/* A key: how far at which frame. */
typedef struct {
    f32 value;
    s32 frame;
} AngleKey;

/* A task that turns a model of the room by keys. */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 slot;            /* 0x06 */
    u8 unk7;
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    s16 timer2;         /* 0x10 */
    u8 unk12[0x1E];
    Mat44 mtx;          /* 0x30 */
} SwingTask;

extern DrawObjFull gPlayers[];
extern u32 gEventFlags[];
extern PlayerByte D_47C804[];
extern s8 D_00491359[];
extern CameraByte D_003AEF84[];
extern u8 gOptionsHalfRate[];
extern RoomModelMats D_00470090;
extern u8 gGameDifficulty[];
extern PlaceNumberRow **D_0074FD30[];    /* by difficulty: four sets of rows */
extern u8 gRoomCamerasCurrent[];
extern u16 D_003AEF56[][0x44];
extern u32 D_0048FE78[];
extern u8 gGamePlayerNo[];
extern AngleKey *D_0024A56C;
extern u8 D_0024B2A8;
extern s32 D_00491278[];

u16 random_number(s32 n);
s32 test_selected_player_BA0_mask20000(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank2_sound_remapped();
void Job_Clear();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void request_or_release_timed_claim_slot_using_local_session_owner();
s32 classify_timed_claim_slot_against_local();
u8 resolve_resource_byte_id_table32(u8 id);
s32 Task_Free();
void initialize_confirmation_selection_and_register_draw_callback_candidate();
void display_indexed_task_message_and_two_confirmation_strings_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void bind_model_slot_to_external_pose_and_copy_current_pose();
void unbind_model_slot_and_clear_external_pose_pointer();

void Job_TurnToNextFlag(Job *j);
void Job_AskThenToggleFlag(FlagSwitchJob *j);
void ModelTask_SwingByKeys(SwingTask *t);

#endif
