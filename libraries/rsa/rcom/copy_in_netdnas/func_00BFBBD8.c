// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00BFBBD8.c */
/* netdnas: seeds the random numbers from the disc drive's clock. */

#include "rcom/netdnas_bsafe.h"

extern s32 func_0072D4D0(Ps2DiscClock *clock); /* fills the disc drive's clock */
extern void func_0072E200(s32 seed);

// src: PES6 src/overlays/https/func_00BFBBD8.c func_00BFBBD8
s32 func_0072E280(void) {
    Ps2DiscClock clock;

    func_0072D4D0(&clock);
    func_0072E200(seedFromDiscClock(&clock));
    return 0;
}
