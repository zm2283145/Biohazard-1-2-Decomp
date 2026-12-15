// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpsdmx.c */
/* CRI stream splitter (MPS): the packet switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpsdmx.c. */
#include "cri/mps.h"

/* Sets the handle's switch for PES packets. */
// src: DW4 src/cri/mpsdmx.c MPS_SetPesSw
int MPS_SetPesSw(MpsHn *mps, int sw) {
    if (MPSLIB_CheckHn(mps) != 0) {
        MPSLIB_SetErr(0, 0xFF020302);
        return;
    }
    mps->pesSw = sw;
}
