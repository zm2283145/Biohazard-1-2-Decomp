// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlyGetSyncMode.c */
/* CRI Sofdec player: what the picture is timed by.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define SFD_COND_SYNC_MODE 15
#define MWSFD_SYNC_NONE 0
#define MWSFD_SYNC_VSYNC 1
#define MWSFD_SYNC_AUDIO 2

char D_002211F0[48] = "E2010802: mwPlyGetSyncMode: handle is invalid.";

char D_00221220[48] = "E2010803: mwPlyGetSyncMode: mode is invalid.";

/* What the picture is timed by (MWSFD_SYNC_*); -1 on an error. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetSyncMode
int mwPlyGetSyncMode(MwsfdPly *ply) {
    int value;
    int mode;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002211F0 /* "E2010802: mwPlyGetSyncMode: handle is invalid." */);
        return -1;
    }
    SFD_GetCond(ply->sfd, SFD_COND_SYNC_MODE, &value);
    switch (value) {
    case 0:
        mode = MWSFD_SYNC_NONE;
        break;
    case 1:
        mode = MWSFD_SYNC_VSYNC;
        break;
    case 2:
        mode = MWSFD_SYNC_AUDIO;
        break;
    default:
        MWSFSVM_Error(D_00221220 /* "E2010803: mwPlyGetSyncMode: mode is invalid." */);
        mode = -1;
        break;
    }
    return mode;
}
