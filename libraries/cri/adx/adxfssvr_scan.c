// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxfssvr_scan.c */
/* CRI ADX player: the file system server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxfssvr.c. */
#ifndef VERSION_F2    /* File 2 lists ADXT_ExecFsSvr itself */
#define ADXT_ExecFsSvr func_00129D60
#endif
#include "cri/cri_adxt.h"

/* Runs the file system server once. */
// src: DW4 src/cri/adxfssvr.c ADXT_ExecFsServer
void ADXT_ExecFsServer(void) {
    ADXT_ExecFsSvr();
}
