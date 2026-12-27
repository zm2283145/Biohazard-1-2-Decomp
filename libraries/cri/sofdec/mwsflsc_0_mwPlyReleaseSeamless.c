// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyReleaseSeamless.c */
/* CRI Sofdec player: ending seamless playing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/cri_mwsfd.h"

char D_00221F10[56] = "E1122635: mwPlyReleaseSeamless: handle is invalid.";

/* Switches linked streams off, so that playing ends with the current file. */
// src: DW4 src/cri/mwsflsc.c mwPlyReleaseSeamless
void mwPlyReleaseSeamless(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221F10 /* "E1122635: mwPlyReleaseSeamless: handle is invalid." */);
        return;
    }
    mwPlyLinkStm(ply, 0);
}

