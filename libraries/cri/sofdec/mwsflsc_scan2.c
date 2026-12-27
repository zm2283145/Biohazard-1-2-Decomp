// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_scan2.c */
/* CRI Sofdec player: looping a movie file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"

void mwPlyEntryFname(MwsfdPly *ply, const char *fname);
void mwPlyStartSeamless(MwsfdPly *ply);
void mwPlySetLpFlg(MwsfdPly *ply, int loop);

char D_00221E80[48] = "E1122630: mwPlyStartFnameLp: handle is invalid.";

char D_00221EB0[48] = "E10915A: mwPlyStartFnameLp: fname is NULL.";

/* Plays a file in a loop. */
// src: DW4 src/cri/mwsflsc.c mwPlyStartFnameLp
void mwPlyStartFnameLp(MwsfdPly *ply, const char *fname) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221E80 /* "E1122630: mwPlyStartFnameLp: handle is invalid." */);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00221EB0 /* "E10915A: mwPlyStartFnameLp: fname is NULL." */);
        return;
    }
    LSC_Stop(ply->lsc);
    mwPlyEntryFname(ply, fname);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}
