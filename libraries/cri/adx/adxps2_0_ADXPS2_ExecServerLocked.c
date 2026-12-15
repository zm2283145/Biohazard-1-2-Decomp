// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_ExecServerLocked.c */
/* CRI ADX on the PS2: running the servers, with a lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"
#include "cri/cri_adxt.h"

extern int adxps2_server_busy;

/* As ADXPS2_ExecServerEx, with the test for a running pass inside the critical section. */
// src: DW4 src/cri/adxps2.c ADXPS2_ExecServerLocked
void ADXPS2_ExecServerLocked(void) {
    ADXM_Lock();
    if (adxps2_server_busy == 0) {
        adxps2_server_busy = 1;
        ADXM_Unlock();
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_server_busy = 0;
    } else {
        ADXM_Unlock();
    }
}
