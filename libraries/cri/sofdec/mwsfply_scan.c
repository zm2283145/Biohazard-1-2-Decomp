// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfply_scan.c */
/* CRI Sofdec player: starting a file, stopping and pausing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c. */
#define mwply_SetFnameAll MWSFPLY_ReqStartFname
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"

void mw_sfd_start_ex(MwsfdPly *ply);
void mwply_SetFnameAll(MwsfdPly *ply, char *fname);

char D_00220E20[40] = "E1122602 mwSfdStop: handle is invalid.";

char D_00220E48[40] = "E1122604 mwSfdPause; handle is invalid.";

char D_00220E70[40] = "E2007 mwSfdPause; can't pause (%s)";

char D_00220E98[] = "ON";

char D_00220EA0[8] = "OFF";

/* Stops the player, starts it again on its own input buffer and asks for the file to be read. ofst and nsct go only
   to two empty functions. */
// src: DW4 src/cri/mwsfply.c mwSfdStartFnameSub
void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct) {
    ply->sj = ply->defSj;
    mwSfdStopDec(ply);
    mw_sfd_start_ex(ply);
    mwply_SetFnameAll(ply, fname);
    MWSFSEE_StartFnameSub1(ply, ofst, nsct);
    MWSFSEE_StartFnameSub2(ply, ofst, nsct);
}

extern char D_00220E20[];

/* Stops the player and its list of files. */
// src: DW4 src/cri/mwsfply.c mwSfdStop
void mwSfdStop(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220E20 /* "E1122602 mwSfdStop: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    mwPlyLinkStm(ply, 0);
    ply->nEntry = 0;
    LSC_Stop(ply->lsc);
}

extern char D_00220E48[];
extern char D_00220E70[];
extern char D_00220E98[];
extern char D_00220EA0[];

/* Pauses the player (sw 1) or lets it go on (0). With the library's "pause bdr" switch on, a movie with sound first
   puts the decode server to sleep, unless its sound is switched off. */
// src: DW4 src/cri/mwsfply.c mwSfdPause
void mwSfdPause(MwsfdPly *ply, int sw) {
    void *sfd;
    int value;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220E48 /* "E1122604 mwSfdPause; handle is invalid." */);
        return;
    }
    sfd = ply->sfd;
    if (ply->pause == 0 && sw == 0) {
        return;
    }
    if (MWSFD_GetPauseBdr() == 1 && ply->cre.type == 1) {
        if (SFD_GetCond(sfd, 6, &value) == 0) {
            if (value == 1) {
                mwlSfdSleepDecSvr(ply);
            }
        } else {
            mwlSfdSleepDecSvr(ply);
        }
    }
    if (SFD_Pause(sfd, sw) != 0) {
        MWSFLIB_SetErrCode(-310);
        MWSFSVM_Error(D_00220E70 /* "E2007 mwSfdPause; can't pause (%s)" */,
                      sw == 1 ? D_00220E98 /* "ON" */ : D_00220EA0 /* "OFF" */);
    }
    mwsst_Pause(&ply->sst, sw);
    ply->pause = sw;
}
