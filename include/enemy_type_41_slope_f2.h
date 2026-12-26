/* FILE 2 ONLY | include > enemy_type_41_slope_f2.h */
#ifndef ENEMY_TYPE_41_SLOPE_F2_H
#define ENEMY_TYPE_41_SLOPE_F2_H

#include "common.h"
#include "actor_f2.h"

/* An enemy of type 41, as far as how its body lies on a slope. */
typedef struct {
    u8 unk0[0xD2C];
    s16 front;          /* 0xD2C */
    u8 unkD2E[0xD3E - 0xD2E];
    s16 rear;           /* 0xD3E */
    u8 unkD40[0x11];
    s8 slope;           /* 0xD51 */
} Enemy41Slope;

extern Vec3 D_0076AEB8;
extern Vec3 D_0076AEC8;
extern Vec3 D_0076AED8;
extern Vec3 D_0076AEE8;

void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Thing_RotateVector();
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

void Enemy41_TiltToFloor(ActorF2 *o, s8 back, s16 step, f32 ahead, f32 behind);

#endif
