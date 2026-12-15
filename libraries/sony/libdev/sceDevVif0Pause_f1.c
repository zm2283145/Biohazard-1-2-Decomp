// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libdev > sceDevVif0Pause_f1.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/game/libdev/sceDevVif0Pause.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceDevVif0GetStat classify_VIF0_status_by_low_state_stall_and_interrupt_masks_candidate
#include "sdk/libdev/libdev_internal.h"

/* Halts VIF0: mode 0 is a forced break (FBRST bit 1), mode 1 a stop (bit 2). Returns 0 in states 0 and 1, where
   nothing is done. */
// src: KFIV src/game/libdev/sceDevVif0Pause.c sceDevVif0Pause
int sceDevVif0Pause(int mode) {
    int status = sceDevVif0GetStat();

    if (status == 0) {
        return 0;
    }
    if (status == 1) {
        return 0;
    }
    if (mode == 0) {
        LIBDEV_REG32(VIF0_FBRST) = 2;
    } else if (mode == 1) {
        LIBDEV_REG32(VIF0_FBRST) = 4;
    }
    return 1;
}
