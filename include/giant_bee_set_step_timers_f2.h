#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > giant_bee_set_step_timers_f2.h */
#ifndef GIANT_BEE_SET_STEP_TIMERS_F2_H
#define GIANT_BEE_SET_STEP_TIMERS_F2_H

#include "common.h"

/* The giant bee, as far as the timers of its step. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x008 */
    s16 timer0;         /* 0x00C: the way it flies */
    s16 timer1;         /* 0x00E: how long the step lasts */
    u8 unk10[0x24 - 0x10];
    void *target;       /* 0x024 */
    u8 unk28[0x92 - 0x28];
    s16 rotY;           /* 0x092 */
    u8 unk94[6];
    s16 aim;            /* 0x09A: the way of the last flight */
    u8 unk9C[0xBFC - 0x9C];
    u8 before[2];       /* 0xBFC: the action before this one */
} TimedGiantBee;

#endif
#endif
