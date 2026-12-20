#ifndef G_MUTANT_PATTERN_H
#define G_MUTANT_PATTERN_H

#include "common.h"
#include "ver.h"

/* Action 1 selects a row when it reaches the 0xFF at the end of a pattern. */
typedef struct {
    u8 pad[VER(0xD23, 0xD3B)];
    u8 pattern;         /* 0xD23 / 0xD3B */
    u8 cursor;          /* 0xD24 / 0xD3C */
} PatternView;

extern u8 D_006E0710[4][6];
extern u16 D_0070BF30[64];

s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);

#endif
