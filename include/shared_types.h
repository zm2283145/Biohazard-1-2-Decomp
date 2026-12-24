/* BOTH GAMES | include > shared_types.h */
#ifndef SHARED_TYPES_H
#define SHARED_TYPES_H

#include "common.h"

typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ActorMotionTrack;

typedef struct {
    u8 unk0[0x12];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14 */
} CodeMenu;

typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

typedef struct {
    u8 unk0[0x1E4];
    ActorMotionTrack l[4];
} ObjLayers;

typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

#endif
