#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > climb_and_press_jobs_f2.h */
#ifndef CLIMB_AND_PRESS_JOBS_F2_H
#define CLIMB_AND_PRESS_JOBS_F2_H

#include "room_model_and_choice_jobs_f2.h"
#include "actor_f2.h"

/* A zone to climb at. */
typedef struct {
    u8 unk0[0x48];
    s32 heading;        /* 0x48 */
    u8 unk4C[0xC];
    s32 how;            /* 0x58 */
    s32 flag;           /* 0x5C */
    u8 unk60[0x18];
    s32 model;          /* 0x78 */
} ClimbZone;

/* The work of the job that climbs. */
typedef struct {
    u8 unk0[0x68];
    s16 wait;           /* 0x68 */
    u8 unk6A[2];
    s32 done;           /* 0x6C */
} ClimbJob;

/* A character, as far as the model it climbs, and where. */
typedef struct {
    u8 unk0[0xABB];
    u8 model;           /* 0xABB */
    Vec3 at;            /* 0xABC */
    s32 heading;        /* 0xAC8 */
} ClimbSpot;

/* The arguments of a job that has the player press along, and its work after them. */
typedef struct {
    s32 flag;           /* 0x00 */
    s32 left;           /* 0x04 */
    s32 row;            /* 0x08 */
    s32 msg;            /* 0x0C */
    s32 wait;           /* 0x10 */
    s32 unk14;
    s32 hold;           /* 0x18 */
    s32 blink;          /* 0x1C */
    u16 want;           /* 0x20 */
    u16 heard;          /* 0x22 */
    s32 second;         /* 0x24 */
} PressAlongArgs;

extern RoomModelMats D_00470090;
extern Vec3 gZoneKind14Offset[2];
extern char D_00755920[];
extern u8 D_00491290[];
extern u16 D_007510D0[][4];
extern u32 D_00491360[];
extern EnemyRowByte D_0071A05A[];
extern char D_00751898[];
extern char D_007518A0[];
extern u8 D_004912DA[];
extern u8 D_00491367[];

s32 func_0058EBD0();
void Claim_RequestOrRelease();
s32 classify_timed_claim_slot_against_local();
void Vec3_Add();
void str_play_vol();
void ItemMenu_CloseStatus(void);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void request_bank1_sound_no_owner();
void Prompt_ShowMessage();
char *get_interaction_prompt_string(s32 id);
s32 Job_WaitIfPlayerBusy();
void clear_slots_over_limit();
void display_two_cached_confirmation_strings();
void create_text_message_unless_suppressed();
void Text_WidenToDoubleByte();
void EnemySet_StepCounter();
void RoomCamera_ReleaseForced(void);
s32 sprintf(char *, const char *, ...);

void Job_RunClimb(Job *j);
void Job_RunPressAlong(Job *j);
void Job_AskToResetSetCounter(Job *j);
extern Vec3 D_00719748;      /* where one stands, from the model of the zone */
void Job_RunStandAtSpot(Job *j);

#endif
#else
/* FILE 2 ONLY | include > climb_and_press_jobs_f2.h */
#ifndef CLIMB_AND_PRESS_JOBS_F2_H
#define CLIMB_AND_PRESS_JOBS_F2_H

#include "room_model_and_choice_jobs_f2.h"
#include "actor_f2.h"

/* A zone to climb at. */
typedef struct {
    u8 unk0[0x48];
    s32 heading;        /* 0x48 */
    u8 unk4C[0xC];
    s32 how;            /* 0x58 */
    s32 flag;           /* 0x5C */
    u8 unk60[0x18];
    s32 model;          /* 0x78 */
} ClimbZone;

/* The work of the job that climbs. */
typedef struct {
    u8 unk0[0x68];
    s16 wait;           /* 0x68 */
    u8 unk6A[2];
    s32 done;           /* 0x6C */
} ClimbJob;

/* A character, as far as the model it climbs, and where. */
typedef struct {
    u8 unk0[0xABB];
    u8 model;           /* 0xABB */
    Vec3 at;            /* 0xABC */
    s32 heading;        /* 0xAC8 */
} ClimbSpot;

/* The arguments of a job that has the player press along, and its work after them. */
typedef struct {
    s32 flag;           /* 0x00 */
    s32 left;           /* 0x04 */
    s32 row;            /* 0x08 */
    s32 msg;            /* 0x0C */
    s32 wait;           /* 0x10 */
    s32 unk14;
    s32 hold;           /* 0x18 */
    s32 blink;          /* 0x1C */
    u16 want;           /* 0x20 */
    u16 heard;          /* 0x22 */
    s32 second;         /* 0x24 */
} PressAlongArgs;

extern RoomModelMats D_00470090;
extern Vec3 gZoneKind14Offset[2];
extern char D_00755920[];
extern u8 D_00491290[];
extern u16 D_007510D0[][4];
extern u32 D_00491360[];
extern EnemyRowByte D_0071A05A[];
extern char D_00751898[];
extern char D_007518A0[];
extern u8 D_004912DA[];
extern u8 D_00491367[];

s32 func_0058EBD0();
void request_or_release_timed_claim_slot_using_local_session_owner();
s32 classify_timed_claim_slot_against_local();
void func_003404F0();
void str_play_vol();
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void request_bank1_sound_no_owner();
void display_indexed_task_message_without_extra_parameter_candidate();
char *get_interaction_prompt_string(s32 id);
s32 set_callback_cancel_phase();
void clear_slots_over_limit();
void display_two_cached_confirmation_strings();
void create_text_message_unless_suppressed();
void Text_WidenToDoubleByte();
void EnemySet_StepCounter();
void RoomCamera_ReleaseForced(void);
s32 sprintf(char *, const char *, ...);

void Job_RunClimb(Job *j);
void Job_RunPressAlong(Job *j);
void Job_AskToResetSetCounter(Job *j);

#endif
#endif
