// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyStartAfsLp.c */
/* CRI Sofdec player: looping a movie from an archive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c. */
#include "cri/lsc.h"
#include "cri/cri_mwsfd.h"

void mwPlyStartSeamless(MwsfdPly *ply);
void mwPlySetLpFlg(MwsfdPly *ply, int loop);
void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid);

char D_00221FB0[48] = "E1122632: mwPlyStartAfsLp: handle is invalid.";

/* Plays file number fid of an AFS archive in a loop. */
// src: DW4 src/cri/mwsflsc.c mwPlyStartAfsLp
void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221FB0 /* "E1122632: mwPlyStartAfsLp: handle is invalid." */);
        return;
    }
    LSC_Stop(ply->lsc);
    mwPlyEntryAfs(ply, patid, fid);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}
