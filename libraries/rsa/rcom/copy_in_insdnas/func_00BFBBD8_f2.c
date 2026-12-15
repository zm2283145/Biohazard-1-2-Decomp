// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BFBBD8_f2.c */
/* insdnas: seeds the random numbers from the disc drive's clock. File 2's insdnas copy of netdnas's func_0072E280. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_006D2958(Ps2DiscClock *clock); /* fills the disc drive's clock */
extern void func_006D3688(s32 seed);

// src: PES6 src/overlays/https/func_00BFBBD8.c func_00BFBBD8
s32 func_006D3708(void) {
    Ps2DiscClock clock;

    func_006D2958(&clock);
    func_006D3688(seedFromDiscClock(&clock));
    return 0;
}
