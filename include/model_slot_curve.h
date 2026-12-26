#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > model_slot_curve.h */
#ifndef MODEL_SLOT_CURVE_H
#define MODEL_SLOT_CURVE_H

#include "common.h"

/* A callback task that drives a bound room model slot along a keyframe curve while go is 1. */
typedef struct {
    u8 unk0[4];
    u8 curve;           /* 0x04: curve table index */
    u8 unk5;
    u8 model;           /* 0x06: room model slot */
    u8 unk7;
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 go;             /* 0x10: 1 while turning */
    s16 unk12;          /* 0x12 */
    u8 unk14[0x30 - 0x14];
    Mat44 mtx;          /* 0x30 */
} TurnTask;

void ModelSlot_TurnYByCurve(TurnTask *t);
void ModelSlot_TurnXByCurve(TurnTask *t);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > model_slot_curve.h */
#ifndef MODEL_SLOT_CURVE_H
#define MODEL_SLOT_CURVE_H

#include "common.h"

/* A callback task that drives a bound room model slot along a keyframe curve while go is 1. */
typedef struct {
    u8 unk0[4];
    u8 curve;           /* 0x04: curve table index */
    u8 unk5;
    u8 model;           /* 0x06: room model slot */
    u8 unk7;
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 go;             /* 0x10: 1 while turning */
    s16 unk12;          /* 0x12 */
    u8 unk14[0x30 - 0x14];
    Mat44 mtx;          /* 0x30 */
} TurnTask;

void ModelSlot_TurnYByCurve(TurnTask *t);
void ModelSlot_TurnXByCurve(TurnTask *t);

#endif

#else
#ifndef MODEL_SLOT_CURVE_H
#define MODEL_SLOT_CURVE_H

#include "common.h"

/* A callback task that drives a bound room model slot along a keyframe curve while go is 1. */
typedef struct {
    u8 unk0[4];
    u8 curve;           /* 0x04: curve table index */
    u8 unk5;
    u8 model;           /* 0x06: room model slot */
    u8 unk7;
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    s16 go;             /* 0x10: 1 while turning */
    s16 unk12;          /* 0x12 */
    u8 unk14[0x30 - 0x14];
    Mat44 mtx;          /* 0x30 */
} TurnTask;

void ModelSlot_TurnYByCurve(TurnTask *t);
void ModelSlot_TurnXByCurve(TurnTask *t);

#endif

#endif
