#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > talk_choice_conditions_f2.h */
#ifndef TALK_CHOICE_CONDITIONS_F2_H
#define TALK_CHOICE_CONDITIONS_F2_H

#include "common.h"
#include "actor_f2.h"
#include "effect.h"

/* A line of talk: its conditions and how they join. */
typedef struct {
    s16 text;           /* 0x00 */
    s8 slot;            /* 0x02 */
    s8 unk3;
    s32 cond[6][2];     /* 0x04 */
    s8 join[6];         /* 0x34 */
    s8 ok[6];           /* 0x3A */
    s32 step;           /* 0x40 */
} TalkConditions;

/* A line of talk as it is on the disc, and how often it was used and answered. */
typedef struct {
    s16 id;             /* 0x00 */
    s8 kind;            /* 0x02 */
    s8 unk3;
    u8 unk4[4];
    s16 used;           /* 0x08 */
    s16 limit;          /* 0x0A */
} TalkRef;

extern s32 D_0075FB84[];    /* by slot: the line to say, plus 1 */

s16 TalkCond_CheckF2();
TalkRef *Talk_GetEntryF2();
s32 Talk_GetReplyLimit();

void Talk_CheckEntryConditions(DrawObjFull *o, TalkConditions *c);

#endif
#else
/* FILE 2 ONLY | include > talk_choice_conditions_f2.h */
#ifndef TALK_CHOICE_CONDITIONS_F2_H
#define TALK_CHOICE_CONDITIONS_F2_H

#include "common.h"
#include "actor_f2.h"
#include "effect.h"

/* A line of talk: its conditions and how they join. */
typedef struct {
    s16 text;           /* 0x00 */
    s8 slot;            /* 0x02 */
    s8 unk3;
    s32 cond[6][2];     /* 0x04 */
    s8 join[6];         /* 0x34 */
    s8 ok[6];           /* 0x3A */
    s32 step;           /* 0x40 */
} TalkConditions;

/* A line of talk as it is on the disc, and how often it was used and answered. */
typedef struct {
    s16 id;             /* 0x00 */
    s8 kind;            /* 0x02 */
    s8 unk3;
    u8 unk4[4];
    s16 used;           /* 0x08 */
    s16 limit;          /* 0x0A */
} TalkRef;

extern s32 D_0075FB84[];    /* by slot: the line to say, plus 1 */

s16 TalkCond_CheckF2();
TalkRef *Talk_GetEntryF2();
s32 read_selected_active_spk_metadata();

void Talk_CheckEntryConditions(DrawObjFull *o, TalkConditions *c);

#endif
#endif
