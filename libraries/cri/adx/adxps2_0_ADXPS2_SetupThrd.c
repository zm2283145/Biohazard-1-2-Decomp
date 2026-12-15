// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_SetupThrd.c */
/* CRI ADX on the PS2: setting up the threads from four priorities.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"

#define ADXPS2_MWIDLE_PRIO 25

void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm) __asm__("expand_legacy_four_word_CRI_worker_configuration_and_initialize");
/* the symbol lists have DW4's name ADXPS2_SetupThrd on ADXM_SetupThrd */
void ADXM_SetupThrd(AdxmThreadPrm *tprm) __asm__("ADXPS2_SetupThrd");

/* Sets up the CRI threads from four priorities: the file system thread comes one after the vertical sync thread, the
   idle thread gets 25. Without prm, the defaults. */
// src: DW4 src/cri/adxps2.c ADXPS2_SetupThrd
void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm) {
    AdxmThreadPrm tprm;
    AdxmThreadPrm *tprmp;
    if (prm != 0) {
        tprm.mainPrio = prm->mainPrio;
        tprm.lockPrio = prm->lockPrio;
        tprm.safePrio = prm->safePrio;
        tprm.vsyncPrio = prm->vsyncPrio;
        tprm.fsPrio = tprm.vsyncPrio + 1;
        tprm.mwIdlePrio = ADXPS2_MWIDLE_PRIO;
        tprmp = &tprm;
    } else {
        tprmp = 0;
    }
    ADXM_SetupThrd(tprmp);
}
