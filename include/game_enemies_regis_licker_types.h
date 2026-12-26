/* BOTH GAMES | include > game_enemies_regis_licker_types.h */
#ifndef GAME_ENEMIES_REGIS_LICKER_TYPES_H
#define GAME_ENEMIES_REGIS_LICKER_TYPES_H

#include "common.h"

/* An actor's three angles and the halfword after them, copied as one. */
typedef struct {
    s16 x, y, z, w;
} Angles4;

typedef struct {
    f32 x, y, z, w;
} Vec4;

/* The Regis Licker as the function that sets it up sees it. */
typedef struct RegisInitView {
    u8 pad0[0x1 - 0x0];
    s8 visible;             /* 0x1 */
    u8 pad2[0x8 - 0x2];
    s8 act[4];              /* 0x8 */
    s16 timerC;             /* 0xC */
    s16 timerE;             /* 0xE */
    u8 pad10[0x38 - 0x10];
    Vec3 pos;               /* 0x38 */
    Vec3 posBefore;         /* 0x44 */
    f32 rot[16];            /* 0x50: the matrix func_00340310 builds from the three angles */
    s16 angleX;             /* 0x90 */
    s16 angleY;             /* 0x92 */
    s16 angleZ;             /* 0x94 */
    u8 pad96[0xF0 - 0x96];
    f32 scale;              /* 0xF0 */
    u8 padF4[0xF6 - 0xF4];
    s8 unkF6;               /* 0xF6 */
    u8 padF7[0x190 - 0xF7];
    u32 drawFlags;          /* 0x190 */
    s32 unk194;             /* 0x194 */
    u8 pad198[0x1A8 - 0x198];
    s32 shadow;             /* 0x1A8 */
    Vec4 unk1AC;            /* 0x1AC */
    Vec4 unk1BC;            /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8;             /* 0x1D8 */
    u8 pad1DC[0x520 - 0x1DC];
    s16 unk520;             /* 0x520 */
    u8 pad522[VER(0x544, 0x540) - 0x522];   /* File 2's offsets follow its Thing layout */
    s16 health;             /* 0x544 / 0x540 */
    u8 pad546[VER(0x551, 0x54D) - VER(0x546, 0x542)];
    s8 unk551;              /* 0x551 */
    s8 lookBone;            /* 0x552 */
    s8 castsShadow;         /* 0x553 */
    u8 pad554[VER(0xB98, 0xBB0) - VER(0x554, 0x550)];
    u8 set;                 /* 0xB98 / 0xBB0: its gEnemySets entry */
    u8 padB99[VER(0xBE8, 0xBFC) - VER(0xB99, 0xBB1)];
    u8 unkBE8[4];           /* 0xBE8 */
    u8 padBEC[VER(0xC36, 0xC54) - VER(0xBEC, 0xC00)];
    s8 unkC36;              /* 0xC36 */
    u8 padC37[VER(0xC70, 0xC8C) - VER(0xC37, 0xC55)];
    Vec4 unkC70;            /* 0xC70 */
    s8 unkC80;              /* 0xC80 */
    u8 padC81[VER(0xC94, 0xCB0) - VER(0xC81, 0xC9D)];
    u32 flagsC94;           /* 0xC94 */
    u8 padC98[VER(0xCE8, 0xD00) - VER(0xC98, 0xCB4)];
    s8 unkCE8;              /* 0xCE8 */
    u8 padCE9[VER(0xCFC, 0xD14) - VER(0xCE9, 0xD01)];
    s8 unkCFC;              /* 0xCFC */
    u8 padCFD[VER(0xD00, 0xD18) - VER(0xCFD, 0xD15)];
} RegisInitView;

#endif
