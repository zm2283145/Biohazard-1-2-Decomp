// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_goto_mwidle_border.c */
/* CRI ADX on the PS2: waiting for the middleware idle thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_mwidle_thid adxm_id_mwidle
#define adxm_tprm adxm_save_tprm
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_mwidle_thid;

void adxm_goto_svr_border(int threadId, int priority);

/* Waits until the middleware idle thread is at the end of a server step. */
// src: DW4 src/cri/adxps2.c adxm_goto_mwidle_border
void adxm_goto_mwidle_border(void *obj) {
    adxm_goto_svr_border(adxm_mwidle_thid, adxm_tprm.mwIdlePrio);
}
