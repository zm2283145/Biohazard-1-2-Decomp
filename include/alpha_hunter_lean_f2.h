/* FILE 2 ONLY | include > alpha_hunter_lean_f2.h */
#ifndef ALPHA_HUNTER_LEAN_F2_H
#define ALPHA_HUNTER_LEAN_F2_H

#include "common.h"
#include "alpha_hunter_f2_decls.h"
#include "parts_model_f2.h"

/* What is known of the floor under an actor, kept while others are looked for. */
typedef struct {
    s32 w[5];
} FloorKept;

/* The hunter's work, as far as how two parts of it lean. */
typedef struct {
    u8 unk0[0x60];
    s16 a;              /* 0x60 */
    u8 unk62[0x10];
    s16 b;              /* 0x72 */
} HunterLean;

extern HunterLean *D_0024B10C;

void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

void AlphaHunter_LeanWithFloor(Thing *o, s8 from, s32 snap);

#endif
