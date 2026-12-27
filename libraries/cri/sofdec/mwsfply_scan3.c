// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfply_scan3.c */
/* CRI Sofdec player: the part of starting that all sources share.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c. */
#define MWSST_Restart MWSST_Reset
#define mwsfsfx_ResetAddInf MWSFTAG_InitTagInf
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void mwsfd_InitForStart(MwsfdPly *ply);
int mwPlySfdStandby(MwsfdPly *ply);
void MWSFFRM_ClearColAdj(MwsfdPly *ply);

char D_00220CE0[48] = "E0203263: mw_sfd_start_ex: RESET failed.";

char D_00220D10[48] = "E201213 mw_sfd_start_ex: can't set AddInfSJ";

/* Resets the Sofdec handle, the colour adjustment and the additional information, then makes the player ready to
   play. */
// src: DW4 src/cri/mwsfply.c mw_sfd_start_ex
void mw_sfd_start_ex(MwsfdPly *ply) {
    void *input;

    MWSFLIB_GetLibWorkPtr();
    if (ply->sfd != 0) {
        if (MWSFCRE_ResetSfdHn(ply) != 0) {
            MWSFSVM_Error(D_00220CE0 /* "E0203263: mw_sfd_start_ex: RESET failed." */);
            return;
        }
        MWSST_Restart(ply);
        MWSFFRM_ClearColAdj(ply);
        MWSFTAG_ResetAinfSj(ply);
        if (MWSFTAG_SetAinfSj(ply) != 0) {
            MWSFSVM_Error(D_00220D10 /* "E201213 mw_sfd_start_ex: can't set AddInfSJ" */);
            return;
        }
        mwsfsfx_ResetAddInf(ply);
    }
    mwsfd_InitForStart(ply);
    mwPlySfdStandby(ply);
    mwSfdPause(ply, ply->pause);
    input = &ply->sst;
    mwsst_Pause(input, 1);
    mwsst_Start(input);
    ply->numSkipDisp = 0;
    ply->linkPrev = 0;
    ply->stat = MWSFD_STAT_PREP;
}

