/* FILE 2 ONLY | include > enemy_type_44_work_f2.h */
#ifndef ENEMY_TYPE_44_WORK_F2_H
#define ENEMY_TYPE_44_WORK_F2_H

#include "common.h"

/* An enemy of type 44, as far as how much it glows and its waits. */
typedef struct {
    u8 unk0[0x232];
    u16 mouthMotion;    /* 0x232: the motion of its third track */
    u8 unk234[0xD24 - 0x234];
    s16 rest;           /* 0xD24: the frames until it may answer a player again */
    s16 steps;          /* 0xD26: the frames until it glows as much as it is to */
    f32 glow;           /* 0xD28: how much it glows, 1 at most */
    f32 glowStep;       /* 0xD2C: how much that changes a frame */
    f32 glowTo;         /* 0xD30: how much it is to glow */
    u8 unkD34[0xD40 - 0xD34];
    s16 swingWait;      /* 0xD40: the frames until it may swing an arm again */
    s16 fade;           /* 0xD42: dead: the frames until it is dark */
    s16 fadeLen;        /* 0xD44: of so many */
} Enemy44Work;

#endif
