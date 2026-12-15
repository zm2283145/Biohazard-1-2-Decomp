// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_scan3.c */
/* CRI Sofdec server: one run over all players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int mwPlyExecSvrHndl(MwsfdPly *ply);
int MWSFSVM_Unlock(int *flag);
void mwsfsvr_CallPreSvr(void);
void mwsfsvr_CallPostSvr(void);

/* One run of the server: every player's step, between the two registered functions. Nothing when a run is already going
   on. Returns whether Sofdec has more to do. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecServer
int mwsfsvr_ExecServer(void *obj) {
    MwsfdWork *work;
    MwsfdPly *ply;
    int i;
    int result;

    if (mwsfd_init_flag != 1) {
        return 0;
    }
    work = MWSFLIB_GetLibWorkPtr();
    if (MWSFSVM_Unlock(&work->svrLock) == 0) {
        return 0;
    }
    ply = work->ply;
    mwsfsvr_CallPreSvr();
    for (i = MWSFD_NPLY - 1; i >= 0; i--) {
        if (ply != 0) {
            mwPlyExecSvrHndl(ply);
        }
        ply++;
    }
    MWSFSVR_SetMwsfdSvrFlg(0);
    result = SFD_IsSvrDone() != 1;
    mwsfsvr_CallPostSvr();
    return result;
}
