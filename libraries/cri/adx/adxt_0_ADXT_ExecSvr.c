// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_ExecSvr.c */
/* CRI ADX player: the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* One server step of every player. */
// src: DW4 src/cri/adxt.c ADXT_ExecSvr
void ADXT_ExecSvr(void) {
    ADXT_ExecServer();
}
