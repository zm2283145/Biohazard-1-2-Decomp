/* FILE 2 ONLY | include > switched_lamps_jobs_f2.h */
#ifndef SWITCHED_LAMPS_JOBS_F2_H
#define SWITCHED_LAMPS_JOBS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "scenario_flag_jobs_f2.h"

/* A job, as far as whether its models are to move. */
typedef struct {
    u8 unk0[0xC];
    s16 on;
} SwitchedModelsJob;

/* Two places. */
typedef struct {
    Vec3 at[2];
} TwoPlaces;

/* The task of a model of the room that a job moves by keys. */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04 */
    u8 which;           /* 0x05 */
    u8 slot;            /* 0x06 */
    u8 unk7;
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    u8 unk10[0x18];
    SwitchedModelsJob *job;   /* 0x28 */
    u8 unk2C[4];
    Mat44 mtx;          /* 0x30 */
} SwitchedModelTask;

/* The arguments of a lamp job. */
typedef struct {
    u8 unk0[0x60];
    s32 first;          /* 0x60 */
    s32 lamps;          /* 0x64 */
    s32 unk68;
    u32 flag;           /* 0x6C */
} LampPatternArgs;

/* What goes with a pattern: its room, the lamps that are on and the variants of rooms. */
typedef struct {
    s16 room;           /* 0x00 */
    u8 unk2[2];
    s8 *flags;          /* 0x04 */
    s8 *variants;       /* 0x08 */
} LampPattern;

/* A room whose variant the pattern changed. */
typedef struct {
    s32 room;           /* 0x00 */
    s32 variant;        /* 0x04 */
    s32 before;         /* 0x08 */
} ChangedVariant;

/* The models of six lamps. */
typedef struct {
    u16 v[6];
} SixLampModels;

/* Two places. */
typedef struct {
    Vec3 at[2];
} TwoSwitchPlaces;

/* The places of six lamps. */
typedef struct {
    Vec3 at[6];
} SixLampPlaces;

/* The work of the job with the switches. */
typedef struct {
    u8 unk0[0xC];
    s16 on;             /* 0x0C */
    s16 wait;           /* 0x0E */
} SwitchLampsJob;

extern SwayKey *D_0074FEB0[];
extern TwoPlaces D_0074FEC0;
extern u32 gGlobalFlags[];
extern ChangedVariant D_0076AE40[];
extern SixLampModels D_0074EF30;
extern TwoSwitchPlaces D_0074EF40;
extern SixLampPlaces D_0074EF60;
extern RoomModelMats D_00470090;

s32 is_session_offline(void);
s32 func_7D63E0(s32 room, s32 variant);
void select_single_resource_variant(s32 room, s32 variant, s32 before);
void *create_callback_task();
void func_005B0DC0(Vec3 *at, s32 dir, s32 how);

void ModelTask_MoveWhenSwitched(SwitchedModelTask *t);
void Job_SetLampPattern(Job *j, s32 k);
void Job_RunSwitchedLamps(Job *j);

#endif
