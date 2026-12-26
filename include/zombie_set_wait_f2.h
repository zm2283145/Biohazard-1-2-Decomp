#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zombie_set_wait_f2.h */
#ifndef ZOMBIE_SET_WAIT_F2_H
#define ZOMBIE_SET_WAIT_F2_H

#include "common.h"

/* A zombie, as far as how long it waits. */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04 */
    u8 unk5[3];
    u8 act[4];          /* 0x08 */
    s16 run;            /* 0x0C */
    s16 timer;          /* 0x0E */
    u8 unk10[0x9A-0x10];
    s16 way;            /* 0x9A */
    u8 unk9C[0x540-0x9C];
    s16 hp;             /* 0x540 */
    u8 unk542[0xBB3-0x542];
    u8 bits;            /* 0xBB3 */
    u8 unkBB4[0xBFC-0xBB4];
    u8 other[2];        /* 0xBFC */
    u8 unkBFE[0xC47-0xBFE];
    u8 waits;           /* 0xC47 */
} WaitingZombie;

extern u8 gFrameStep;

u16 random_number(s32);
s16 Enemy_RandomWaitFrames(void);
s16 Enemy_RollWaitByDifficulty();
void Zombie_RandomiseChaseWait();

void Zombie_SetWait(WaitingZombie *t);

#endif
#endif
