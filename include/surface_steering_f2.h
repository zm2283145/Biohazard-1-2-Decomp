/* FILE 2 ONLY | include > surface_steering_f2.h */
#ifndef SURFACE_STEERING_F2_H
#define SURFACE_STEERING_F2_H

#include "common.h"
#include "actor_f2.h"
#include "row_views_f2.h"

/* A licker, as far as how it walks on walls. */
typedef struct {
    u8 unk0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4C];
    s16 rot[3];         /* 0x90 */
    u8 unk96[0x26];
    f32 size;           /* 0xBC */
    f32 velocity[3];    /* 0xC0 */
    u8 unkCC[0xAEF];
    u8 wall;            /* 0xBBB */
    u8 unkBBC[0x3A];
    s16 maxTurn;        /* 0xBF6 */
    u8 unkBF8[0x5E];
    u8 flags;           /* 0xC56 */
    u8 unkC57[0xC1];
    Vec3 ahead;         /* 0xD18 */
    u8 unkD24[0x1C];
    f32 top;            /* 0xD40 */
    f32 bottom;         /* 0xD44 */
} WallWalker;

extern EnemyRowByte D_0071A069[];

f32 flvecCalcLength(const void *v);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void func_003404F0();
s32 Grid_ShortenSegment();
s16 heading_to_target_aligned();
s16 S16_ClampAbs(s16 v, s16 lim);
s16 Licker_GetHeadingToPoint();

void Scissortail_SteerOffSurface(ActorF2 *o);
s8 Licker_SteerOffSurface(WallWalker *o);

#endif
