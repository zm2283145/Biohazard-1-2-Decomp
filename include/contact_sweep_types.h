/* BOTH GAMES | include > contact_sweep_types.h */
/* What the sweeps of a character's hit segments against the room and the characters read: the hit record and its
   definition, a segment of the hit shape, and the character that owns it. */
#ifndef CONTACT_SWEEP_TYPES_H
#define CONTACT_SWEEP_TYPES_H

#include "common.h"

typedef struct {
    u8 unk0[0x16];
    u8 blockMask;       /* 0x16 */
} SegHitDef;

typedef struct {
    u8 unk0[0x14];
    SegHitDef *def;     /* 0x14 */
    u8 unk18;
    u8 flags;           /* 0x19 */
    u8 unk1A;
    u8 result;          /* 0x1B */
    f32 end[3];         /* 0x1C */
    u8 unk28;           /* 0x28 */
} SegHit;

typedef struct {
    f32 from[3];        /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 len;            /* 0x18 */
    u16 bone;           /* 0x1A */
} SegDef;

/* The hit shape a segment belongs to. */
typedef struct {
    s32 kind;           /* 0x00 */
    SegDef *seg;        /* 0x04 */
} SegHitDefHolder;

/* A line to draw, a colour at each end. */
typedef struct {
    Vec3 v0;
    Vec3 v1;
    u32 color[2];
} SegLine;

typedef struct {
    u8 unk0[2];
    u8 kind;            /* 0x02 */
    u8 unk3[0x34 - 3];
    u8 *bones;          /* 0x34 */
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    u8 mat[0x138];      /* 0x50 */
    s8 unk188;          /* 0x188 */
} SegOwner;

#endif
