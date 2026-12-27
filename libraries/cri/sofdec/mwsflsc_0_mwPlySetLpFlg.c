// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlySetLpFlg.c */
/* CRI Sofdec player: the loop switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

char D_00221E50[48] = "E1122641: mwPlySetLpFlg: handle is invalid.";

/* With 1, each file of the list goes back to its end when it is done. */
// src: DW4 src/cri/mwsflsc.c mwPlySetLpFlg
void mwPlySetLpFlg(MwsfdPly *ply, int loop) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221E50 /* "E1122641: mwPlySetLpFlg: handle is invalid." */);
        return;
    }
    LSC_SetLpFlg(ply->lsc, loop);
}
