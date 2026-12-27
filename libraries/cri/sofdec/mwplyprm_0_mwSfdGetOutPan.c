// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwSfdGetOutPan.c */
/* CRI Sofdec player: the sound's pan.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

char D_002213C8[48] = "E1122608 mwSfdGetOutPan: handle is invalid.";

/* The pan of one sound channel; 0 for a bad handle. */
// src: DW4 src/cri/mwplyprm.c mwSfdGetOutPan
int mwSfdGetOutPan(MwsfdPly *ply, int channel) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002213C8 /* "E1122608 mwSfdGetOutPan: handle is invalid." */);
        return 0;
    }
    return MWSFRNA_GetOutPan(ply, channel);
}
