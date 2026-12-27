// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetNumSkipDec.c */
/* CRI Sofdec player: frames not decoded.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

char D_00220FE8[56] = "E1122619: mwPlyGetNumSkipDec: handle is invalid.";

/* How many frames were not decoded for lack of time; empty B pictures are counted apart. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumSkipDec
int mwPlyGetNumSkipDec(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220FE8 /* "E1122619: mwPlyGetNumSkipDec: handle is invalid." */);
        return 0;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    return inf.numSkip - inf.numSkipEmptyB;
}

