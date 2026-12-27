// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_scan3.c */
/* CRI Sofdec player: its effects handle, and choosing what the picture is timed by.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

#define SFD_COND_SYNC_MODE 15
#define MWSFD_SYNC_NONE 0
#define MWSFD_SYNC_VSYNC 1
#define MWSFD_SYNC_AUDIO 2

char D_002211C0[48] = "E1122626: mwPlySetSyncMode: handle is invalid.";

/* The effects (SFX) handle that converts the player's frames. */
// src: DW4 src/cri/mwplyprm.c MWSFD_GetSfxHn
void *MWSFD_GetSfxHn(MwsfdPly *ply) {
    return ply->sfx;
}

extern char D_002211C0[];

/* Sets what the picture is timed by (MWSFD_SYNC_*). A movie without sound takes the vertical sync in place of the
   sound. */
// src: DW4 src/cri/mwplyprm.c mwPlySetSyncMode
void mwPlySetSyncMode(MwsfdPly *ply, int mode) {
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002211C0 /* "E1122626: mwPlySetSyncMode: handle is invalid." */);
        return;
    }
    sfd = ply->sfd;
    if (mode == MWSFD_SYNC_NONE) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 0);
        return;
    }
    if (mode == MWSFD_SYNC_VSYNC) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 1);
        return;
    }
    if (mode == MWSFD_SYNC_AUDIO) {
        if (ply->cre.type == 1) {
            SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 2);
            return;
        }
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 1);
        return;
    }
}
