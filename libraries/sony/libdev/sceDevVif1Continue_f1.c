// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libdev > sceDevVif1Continue_f1.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/game/libdev/sceDevVif1Continue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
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
