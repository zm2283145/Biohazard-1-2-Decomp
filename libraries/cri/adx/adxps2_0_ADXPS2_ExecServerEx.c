// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_ExecServerEx.c */
/* CRI ADX on the PS2: running the servers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "cri/adx_ps2.h"
#include "cri/cri_adxt.h"

extern int adxps2_server_busy;

/* Runs the player server and the file system server once, unless they are running already. */
// src: DW4 src/cri/adxps2.c ADXPS2_ExecServerEx
int ADXPS2_ExecServerEx(void) {
    if (adxps2_server_busy == 0) {
        adxps2_server_busy = 1;
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_server_busy = 0;
    }
    return 0;
}
