#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > scenario_room_tasks.h */
#ifndef SCENARIO_ROOM_TASKS_H
#define SCENARIO_ROOM_TASKS_H

/* The room tasks that two of File 1's scenarios start by number (resolve_scenario_callback_pointer picks the table by
   scenario): Below Freezing Point's eight and The Hive's two. Used by scenario_room_tasks_f1.c. */

#include "common.h"

/* A model in the room's list of models: whether it is in use, which kind it is and where, and the parameters its
   sound tasks watch. */
typedef struct ListedModel {
    s8 active;              /* 0x000 */
    u8 pad1[0x1C - 1];
    struct ListedModel *next;   /* 0x01C */
    u8 pad20[0x30 - 0x20];
    u8 kind;                /* 0x030 */
    u8 pad31[0x38 - 0x31];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x1F0 - 0x94];
    f32 *anchor;            /* 0x1F0: the matrix its sound comes from */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param[3];           /* 0x214 */
} ListedModel;

/* A task that follows one model and requests sounds from it (step 0 finds the model, 1 watches it, 2 and 3 wait or
end). The tasks of fixed sounds use only the step and the time. */
typedef struct {
    u8 pad0[4];
    u8 variant;             /* 0x04: set by the script: which model to follow, or which side (spot and sound) */
    u8 pad5[3];
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames until it may request again */
    s16 flip;               /* 0x0E */
    u8 pad10[0x24 - 0x10];
    ListedModel *model;     /* 0x24 */
} ModelSoundJob;

/* The four kinds of model the variants of a task look for, read as one doubleword. */
typedef union {
    s16 kind[4];
    s64 all;
} ModelKinds;

/* Two positions, or two sound ids, side by side. */
typedef struct {
    Vec3 v[2];
} PosPair;
typedef struct {
    s32 id[2];
} IdPair;

extern ListedModel *gRoomModelList;     /* the room's list of models */
extern s16 gLowParamSoundModelKinds[4];           /* per variant: the kind of model the low-parameter sound task looks
                                                     for */
extern u16 gYawSoundModelKinds[4];           /* per variant: the kind the yaw-limit sound task looks for */
extern u16 gHeightSoundModelKinds[4];           /* per variant: the kind the height sound task looks for */
extern s16 gBelowFreezingYawLimits[];            /* 2 rows of 3, per variant: the yaw it reacts at going up (row 0) and
                                                    going down (row 1) */
extern f32 D_00239DC0;              /* a small positive number */
extern f32 D_00239DBC;              /* a small negative number */
extern Vec3 gBelowFreezingAmbientPos;             /* where the ambient sound plays (Below Freezing Point) */
extern Vec3 gBelowFreezingFixedSoundPos;             /* where the fixed sound plays */
extern Vec3 gHiveAmbientPos;             /* where the ambient sound plays (The Hive) */
extern PosPair gBelowFreezingFlagSoundPos;          /* where the two flag sounds play */
extern PosPair gBelowFreezingSideSoundPos;          /* where each side's sound plays */
extern IdPair gBelowFreezingSideSoundIds;           /* each side's sound */
extern u32 gEventFlags[];

u16 random_number(s32 which);
void request_bank1_sound_at_pos(f32 *pos, s32 id);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos);

void below_freezing_play_yaw_limit_sound(ModelSoundJob *job);
void below_freezing_play_ambient_sound(ModelSoundJob *job);
void below_freezing_play_kind16_sound(ModelSoundJob *job);
void below_freezing_play_low_param_sound(ModelSoundJob *job);
void below_freezing_play_flag_sounds(ModelSoundJob *job);
void below_freezing_play_fixed_sound(void *task);
void below_freezing_reserve_side_sound(ModelSoundJob *job);
void below_freezing_wait_for_event_sound(void *task);
void hive_play_height_sound(ModelSoundJob *job);
void hive_play_ambient_sound(ModelSoundJob *job);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > scenario_room_tasks.h */
#ifndef SCENARIO_ROOM_TASKS_H
#define SCENARIO_ROOM_TASKS_H

/* The room tasks that two of File 1's scenarios start by number (resolve_scenario_callback_pointer picks the table by
   scenario): Below Freezing Point's eight and The Hive's two. Used by scenario_room_tasks_f1.c. */

#include "common.h"

/* A model in the room's list of models: whether it is in use, which kind it is and where, and the parameters its
   sound tasks watch. */
typedef struct ListedModel {
    s8 active;              /* 0x000 */
    u8 pad1[0x1C - 1];
    struct ListedModel *next;   /* 0x01C */
    u8 pad20[0x30 - 0x20];
    u8 kind;                /* 0x030 */
    u8 pad31[0x38 - 0x31];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x1F0 - 0x94];
    f32 *anchor;            /* 0x1F0: the matrix its sound comes from */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param[3];           /* 0x214 */
} ListedModel;

/* A task that follows one model and requests sounds from it (step 0 finds the model, 1 watches it, 2 and 3 wait or
end). The tasks of fixed sounds use only the step and the time. */
typedef struct {
    u8 pad0[4];
    u8 variant;             /* 0x04: set by the script: which model to follow, or which side (spot and sound) */
    u8 pad5[3];
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames until it may request again */
    s16 flip;               /* 0x0E */
    u8 pad10[0x24 - 0x10];
    ListedModel *model;     /* 0x24 */
} ModelSoundJob;

/* The four kinds of model the variants of a task look for, read as one doubleword. */
typedef union {
    s16 kind[4];
    s64 all;
} ModelKinds;

/* Two positions, or two sound ids, side by side. */
typedef struct {
    Vec3 v[2];
} PosPair;
typedef struct {
    s32 id[2];
} IdPair;

extern ListedModel *D_0023BDDC;     /* the room's list of models */
extern s16 gLowParamSoundModelKinds[4];           /* per variant: the kind of model the low-parameter sound task looks
                                                     for */
extern u16 gYawSoundModelKinds[4];           /* per variant: the kind the yaw-limit sound task looks for */
extern u16 gHeightSoundModelKinds[4];           /* per variant: the kind the height sound task looks for */
extern s16 gBelowFreezingYawLimits[];            /* 2 rows of 3, per variant: the yaw it reacts at going up (row 0) and
                                                    going down (row 1) */
extern f32 D_00239DC0;              /* a small positive number */
extern f32 D_00239DBC;              /* a small negative number */
extern Vec3 gBelowFreezingAmbientPos;             /* where the ambient sound plays (Below Freezing Point) */
extern Vec3 gBelowFreezingFixedSoundPos;             /* where the fixed sound plays */
extern Vec3 gHiveAmbientPos;             /* where the ambient sound plays (The Hive) */
extern PosPair gBelowFreezingFlagSoundPos;          /* where the two flag sounds play */
extern PosPair gBelowFreezingSideSoundPos;          /* where each side's sound plays */
extern IdPair gBelowFreezingSideSoundIds;           /* each side's sound */
extern u32 gEventFlags[];

u16 random_number(s32 which);
void request_bank1_sound_at_pos(f32 *pos, s32 id);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos);

void below_freezing_play_yaw_limit_sound(ModelSoundJob *job);
void below_freezing_play_ambient_sound(ModelSoundJob *job);
void below_freezing_play_kind16_sound(ModelSoundJob *job);
void below_freezing_play_low_param_sound(ModelSoundJob *job);
void below_freezing_play_flag_sounds(ModelSoundJob *job);
void below_freezing_play_fixed_sound(void *task);
void below_freezing_reserve_side_sound(ModelSoundJob *job);
void below_freezing_wait_for_event_sound(void *task);
void hive_play_height_sound(ModelSoundJob *job);
void hive_play_ambient_sound(ModelSoundJob *job);

#endif

#else
#ifndef SCENARIO_ROOM_TASKS_H
#define SCENARIO_ROOM_TASKS_H

/* The room tasks that two of File 1's scenarios start by number (resolve_scenario_callback_pointer picks the table by
   scenario): Below Freezing Point's eight and The Hive's two. Used by scenario_room_tasks_f1.c. */

#include "common.h"

/* A model in the room's list of models: whether it is in use, which kind it is and where, and the parameters its
   sound tasks watch. */
typedef struct ListedModel {
    s8 active;              /* 0x000 */
    u8 pad1[0x1C - 1];
    struct ListedModel *next;   /* 0x01C */
    u8 pad20[0x30 - 0x20];
    u8 kind;                /* 0x030 */
    u8 pad31[0x38 - 0x31];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x1F0 - 0x94];
    f32 *anchor;            /* 0x1F0: the matrix its sound comes from */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param[3];           /* 0x214 */
} ListedModel;

/* A task that follows one model and requests sounds from it (step 0 finds the model, 1 watches it, 2 and 3 wait or
end). The tasks of fixed sounds use only the step and the time. */
typedef struct {
    u8 pad0[4];
    u8 variant;             /* 0x04: set by the script: which model to follow, or which side (spot and sound) */
    u8 pad5[3];
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames until it may request again */
    s16 flip;               /* 0x0E */
    u8 pad10[0x24 - 0x10];
    ListedModel *model;     /* 0x24 */
} ModelSoundJob;

/* The four kinds of model the variants of a task look for, read as one doubleword. */
typedef union {
    s16 kind[4];
    s64 all;
} ModelKinds;

/* Two positions, or two sound ids, side by side. */
typedef struct {
    Vec3 v[2];
} PosPair;
typedef struct {
    s32 id[2];
} IdPair;

extern ListedModel *D_0023BDDC;     /* the room's list of models */
extern s16 gLowParamSoundModelKinds[4];           /* per variant: the kind of model the low-parameter sound task looks
                                                     for */
extern u16 gYawSoundModelKinds[4];           /* per variant: the kind the yaw-limit sound task looks for */
extern u16 gHeightSoundModelKinds[4];           /* per variant: the kind the height sound task looks for */
extern s16 gBelowFreezingYawLimits[];            /* 2 rows of 3, per variant: the yaw it reacts at going up (row 0) and
                                                    going down (row 1) */
extern f32 D_00239DC0;              /* a small positive number */
extern f32 D_00239DBC;              /* a small negative number */
extern Vec3 gBelowFreezingAmbientPos;             /* where the ambient sound plays (Below Freezing Point) */
extern Vec3 gBelowFreezingFixedSoundPos;             /* where the fixed sound plays */
extern Vec3 gHiveAmbientPos;             /* where the ambient sound plays (The Hive) */
extern PosPair gBelowFreezingFlagSoundPos;          /* where the two flag sounds play */
extern PosPair gBelowFreezingSideSoundPos;          /* where each side's sound plays */
extern IdPair gBelowFreezingSideSoundIds;           /* each side's sound */
extern u32 gEventFlags[];

u16 random_number(s32 which);
void request_bank1_sound_at_pos(f32 *pos, s32 id);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos);

void below_freezing_play_yaw_limit_sound(ModelSoundJob *job);
void below_freezing_play_ambient_sound(ModelSoundJob *job);
void below_freezing_play_kind16_sound(ModelSoundJob *job);
void below_freezing_play_low_param_sound(ModelSoundJob *job);
void below_freezing_play_flag_sounds(ModelSoundJob *job);
void below_freezing_play_fixed_sound(void *task);
void below_freezing_reserve_side_sound(ModelSoundJob *job);
void below_freezing_wait_for_event_sound(void *task);
void hive_play_height_sound(ModelSoundJob *job);
void hive_play_ambient_sound(ModelSoundJob *job);

#endif

#endif
