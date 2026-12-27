/* FILE 2 ONLY | include > enemy_type_18_cling_to_wall_f2.h */
#ifndef ENEMY_TYPE_18_CLING_TO_WALL_F2_H
#define ENEMY_TYPE_18_CLING_TO_WALL_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "clearbytes.h"

/* An enemy on a wall: how it was pushed, and the wall it hangs on. */
typedef struct {
    u8 unk0[0xD8];
    Vec3 pushLocal;     /* 0xD8 */
    Vec3 pushWorld;     /* 0xE4 */
    u8 unkF0[0xD2C - 0xF0];
    Vec3 normal;        /* 0xD2C */
    Vec3 hit;           /* 0xD38 */
    f32 lean[4];        /* 0xD44 */
} WallClinger;

extern f32 D_00239D30;
extern Vec3 D_00720298;    /* how far ahead it looks */

void func_003404F0();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
s16 func_00346C50();
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);

s32 Enemy18_ClingToWall(WallClinger *w);

#endif
