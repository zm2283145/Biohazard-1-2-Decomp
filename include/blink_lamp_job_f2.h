#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > blink_lamp_job_f2.h */
#ifndef BLINK_LAMP_JOB_F2_H
#define BLINK_LAMP_JOB_F2_H

#include "room_model_and_choice_jobs_f2.h"
#include "world_state.h"
#include "options.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "item.h"

/* A lamp of the room. */
typedef struct BlinkingLamp {
    u8 unk0[0x1C];
    struct BlinkingLamp *next;/* 0x1C */
    u8 unk20[0x10];
    u8 id;              /* 0x30 */
    u8 unk31[0x167];
    f32 bright;         /* 0x198 */
    u8 unk19C[0x78];
    f32 unk214;
} BlinkingLamp;

/* The job, as far as its lamp. */
typedef struct {
    u8 unk0[0x20];
    BlinkingLamp *lamp;     /* 0x20 */
    u8 unk24[0xC];
    f32 rate;           /* 0x30 */
} BlinkJob;

/* What the job is given. */
typedef struct {
    s32 flag;           /* 0x00 */
    s32 done;           /* 0x04 */
    s32 left;           /* 0x08 */
    s32 lamp;           /* 0x0C */
    s32 who;            /* 0x10 */
} BlinkArgs;

extern BlinkingLamp *D_0024AF94;



void Job_BlinkLampForCharacter(void *who);

#endif
#endif
