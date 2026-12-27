// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumDropFrm.c */
/* CRI Sofdec player: frames dropped.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"

int mwPlyGetNumSkipDec(MwsfdPly *ply);

char D_00220FB8[48] = "E202232: mwPlyGetNumDropFrm: handle is invalid.";

/* How many frames were dropped: not decoded or decoded but not shown. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumDropFrm
int mwPlyGetNumDropFrm(MwsfdPly *ply) {
    int numSkipDec;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220FB8 /* "E202232: mwPlyGetNumDropFrm: handle is invalid." */);
        return 0;
    }
    numSkipDec = mwPlyGetNumSkipDec(ply);
    return numSkipDec + mwPlyGetNumSkipDisp(ply);
}

