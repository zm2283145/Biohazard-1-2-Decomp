#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > g_mutant_pattern.h */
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

#else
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

typedef struct {
    s16 a;
    s16 b;
    s16 frames;
} GMutantRecoilPreset;

typedef struct {
    s16 angX;           /* 0x00 */
    s16 angY;           /* 0x02 */
    s16 angZ;           /* 0x04 */
    s16 pad6;
    s16 stepX;          /* 0x08 */
    s16 stepY;          /* 0x0A */
    u8 padC[4];
    u8 phase;           /* 0x10 */
    u8 boneIdx;         /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 pad13;
} GMutantRecoilSlot;    /* 0x14 */

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM_VER(0xCD8, 0xCF0)];
            GMutantRecoilSlot recoil[2];
        };
    };
} GMutantRecoilView;

extern GMutantRecoilPreset D_006E0580[];
extern u8 gFrameStep;
void GMutant_StepBoneRecoil(GMutantRecoilView *t);

#endif

#endif
