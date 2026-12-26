/* BOTH GAMES | include > enemy_type_18_tilt_f2_names.h */
#ifndef ENEMY_TYPE_18_TILT_F2_NAMES_H
#define ENEMY_TYPE_18_TILT_F2_NAMES_H

/* What File 2 has only in enemy_type_18_tilt_f2.c, or names differently there. */

#include "common.h"
#include "thing.h"

#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "giant_spider.h"

f32 flArcCos(f32 x);
f32 flAbs(f32 x);
extern Vec3 D_007202A8;
extern Vec3 D_007202B8;
extern f32 D_002492A4;
extern f32 D_0024928C;
extern f32 D_00239D50;
extern f32 kTinyX;

/* Enemy type 18, as far as how long it is. */
typedef struct {
    u8 pad0[0xC55];
    u8 noTilt;              /* 0xC55: not 0: leave its tilt alone */
    u8 padC56[0xC94 - 0xC56];
    f32 ahead;              /* 0xC94: added to both distances */
    f32 front;              /* 0xC98: scales them */
} SpiderSpan;

#endif
