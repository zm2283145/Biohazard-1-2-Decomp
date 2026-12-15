// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdrsc_scan.c */
/* CRI Sofdec player: letting the idle thread run.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfdrsc.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void ADXM_WaitVsync(void);

/* Waits for a vertical sync, so that the idle thread can decode, with the scratchpad given to the movie for that
   time. */
// src: DW4 src/cri/mwsfdrsc.c mwPlySwitchToIdle
void mwPlySwitchToIdle(void) {
    mwPlySaveRsc();
    ADXM_WaitVsync();
    mwPlyRestoreRsc();
}

