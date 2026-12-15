// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVif1Continue_f2.c */
/* Sony's device library (libdev): letting VIF1 go on.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/game/libdev/sceDevVif1Continue.c. */
#define sceDevVif1GetStat classify_VIF1_status_by_low_state_stall_and_interrupt_masks_candidate
#include "sdk/libdev/libdev_internal.h"

/* Cancels VIF1's stall (FBRST bit 3). Returns 0 and does nothing unless VIF1 is in state 1. */
// src: KFIV src/game/libdev/sceDevVif1Continue.c sceDevVif1Continue
int sceDevVif1Continue(void) {
    if (sceDevVif1GetStat() != 1) {
        return 0;
    }
    LIBDEV_REG32(VIF1_FBRST) = 8;
    return 1;
}
