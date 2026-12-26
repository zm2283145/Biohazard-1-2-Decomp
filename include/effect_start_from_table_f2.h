#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effect_start_from_table_f2.h */
#ifndef EFFECT_START_FROM_TABLE_F2_H
#define EFFECT_START_FROM_TABLE_F2_H

#include "effect_parts.h"
#include "common.h"
#include "effect.h"
#include "vu0.h"

/* An effect of the table. */
typedef struct {
    s16 id;             /* 0x00 */
    u8 partsOn;         /* 0x02 */
    u8 delay;           /* 0x03 */
    u16 flags;          /* 0x04 */
} EffectTableRow;

/* How an effect is turned. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} EffectTurn;

/* A part of an effect. */
typedef struct {
    u8 unkU[4];
    u8 id;              /* 0x04 */
    u8 kind;            /* 0x05 */
    u8 bone;            /* 0x06 */
    u8 unk7;
} StartedPartDef;

/* The motion of an effect. */
typedef struct {
    s32 parts;          /* 0x00 */
    u8 unk4[8];
    u16 nparts;         /* 0x0C */
    u8 unkE[4];
    s16 time;           /* 0x12 */
} EffectTrack;

/* The models and motions of the effects. */
typedef struct {
    u8 unkU[0x18];
    void *models;       /* 0x18 */
    EffectTrack *tracks;      /* 0x1C */
} EffectPack;

/* A part that runs. */
typedef struct {
    u8 unk0;
    u8 kind;            /* 0x01 */
    s16 id;             /* 0x02 */
    u32 flags;          /* 0x04 */
    Obj250L *owner;     /* 0x08 */
} EffectPartNow;

/* The parts of an effect and their pictures. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} StartedPartList;

/* Where the effects are in the work memory (gOptions.workMemory). */
enum {
    WORK_EFFECTS = 0x301000,                /* their models and motions */
    WORK_EFFECT_MODEL_COUNTS = 0x301300     /* how many models each may pick from */
};

extern s32 D_3137FC[];
extern EffectTableRow D_00720B70[];
extern f32 D_00249334;
extern f32 D_00249138;

Obj250L *Effect_AllocFromId();
u16 random_number();
/* match: declared here as the original's caller saw it. */
void bind_effect_resource_id_model_index(void *, u16, s16);
void Effect_UpdateTimedParts();
void Effect_DrawQueuedPart();
void tick_delayed_effect_spawner();
void Mtx_SetAngles(s32, s32, s32, Mat44 *);
EffectPart *Effect_TakePart();
s16 IdList_IndexOf();

Obj250L *Effect_StartFromTable(s32 id, Mat44 *m, Vec3 *pos, EffectTurn *rot);

#endif
#endif
