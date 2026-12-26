#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > push_walk_steps.h */
#ifndef PUSH_WALK_STEPS_H
#define PUSH_WALK_STEPS_H

#include "common.h"
#include "ver.h"
#include "object.h"

s16 func_00346C50(const f32 *a, const f32 *b);
s16 get_shorter_turn_direction(s16 from, s16 to);
f32 flAbs(f32 x);
extern f32 D_00239DFC;
#ifdef VERSION_F2
extern f32 D_002492A4;      /* 0.6: below it the slowest walk with the weapon up */
extern u32 gWeapons[][0x11];
#endif

#endif

#else
/* BOTH GAMES | include > push_walk_steps.h */
#ifndef PUSH_WALK_STEPS_H
#define PUSH_WALK_STEPS_H

#include "common.h"
#include "ver.h"
#include "object.h"

s16 func_00346C50(const f32 *a, const f32 *b);
s16 get_shorter_turn_direction(s16 from, s16 to);
f32 flAbs(f32 x);
extern f32 D_00239DFC;
#ifdef VERSION_F2
extern f32 D_002492A4;      /* 0.6: below it the slowest walk with the weapon up */
extern u32 gWeapons[][0x11];
#endif

#endif

#endif
