// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwPlyExecSvrHndl.c */
/* CRI Sofdec server: running one player's step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */


int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);
int MWSFD_GetReqSvrBdrLib(void);
int mwsfd_ExecSvrHndl(MwsfdPly *ply);

char D_002221C8[40] = "E1071901 mwPlyExecSvrHndl: NULL handle.";

/* Runs a player's server step, unless the player is not in use, already in a step, or the server is asked to stay out.
   Returns whether Sofdec has more to do. Reports an error without a handle. */
// src: DW4 src/cri/mwsfsvr.c mwPlyExecSvrHndl
int mwPlyExecSvrHndl(MwsfdPly *ply) {
    if (mwsfd_init_flag != 1) {
        return 0;
    }
    if (ply == 0) {
        MWSFSVM_Error(D_002221C8 /* "E1071901 mwPlyExecSvrHndl: NULL handle." */);
        return 0;
    }
    /* match: read as volatile; without it the load moves up into the delay slot of the test before it */
    if (*(volatile int *)&ply->used != 1) {
        return 0;
    }
    if (MWSFSVR_GetHnMwplySvrFlg(ply) == 1) {
        return 0;
    }
    if (MWSFD_GetReqSvrBdrLib() == 1) {
        return 0;
    }
    return mwsfd_ExecSvrHndl(ply);
}
