// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr.c */
/* CRI Sofdec server: starting playback, the vertical sync work and a player's step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#define mwsfsvr_cur_ply mwsfd_hn_last
#define mwsfsvr_vsync_cnt mwg_field_no
#define mwsfsvr_vsync_cnt2 mwg_vcnt
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern int mwsfsvr_vsync_cnt;
extern volatile int mwsfsvr_vsync_cnt2;    /* match: volatile; without it the second count is shorter */
extern MwsfdPly *mwsfsvr_cur_ply;
extern const char mwply_lnk_err_msg[];

void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);
void ADXM_WaitVsync(void);
void SFD_VbIn(void);
void mwsfsvr_SyncStartSst(MwsfdPly *ply);
int MWSFSVM_Unlock(int *flag);
int mwSfdExecDecSvrHndl(MwsfdPly *ply);

int mwg_field_no = 0;

MwsfdPly *mwsfd_hn_last = 0;

volatile int mwg_vcnt = 0;

/* Asks the server to stay out of the player and waits, up to 10 frames, until it has left it. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecForceSvrBdr
void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply) {
    int i;

    for (i = 0; i < 10; i++) {
        MWSFD_SetReqSvrBdrHn(ply, 1);
        ADXM_WaitVsync();
        MWSFD_SetReqSvrBdrHn(ply, 0);
        if (ply->svrBusy == 0) {
            break;
        }
    }
}

/* Starts playback once the Sofdec handle is prepared, with the player's pause and link switches. */
// src: DW4 src/cri/mwsfsvr.c mwply_CheckPreparedStm
void mwsfsvr_StartSfd(MwsfdPly *ply) {
    if (SFD_GetHnStat(ply->sfd) == 3) {
        mwPlySfdStart(ply);
        if (ply->pause == 0) {
            mwSfdPause(ply, 0);
        }
        if (ply->linkReq == 1 && SFD_SetConcatPlay(ply->sfd) != 0) {
            MWSFSVM_Error(mwply_lnk_err_msg);
        }
    }
}

/* Counts the vertical sync and runs Sofdec's own vertical sync step, unless another call is in it. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_VsyncProc
void mwsfsvr_VsyncProc(void) {
    int *execLock;

    mwsfsvr_vsync_cnt++;
    mwsfsvr_vsync_cnt2++;
    if (mwsfd_init_flag == 1) {
        execLock = &MWSFLIB_GetLibWorkPtr()->execLock;
        if (MWSFSVM_Unlock(execLock) != 0) {
            if (mwsfd_init_flag == 1) {
                SFD_VbIn();
            }
            *execLock = 0;
        }
    }
}

/* One server step of a player in use: Sofdec's step, then the player's own. Returns whether Sofdec has more to do. */
// src: DW4 src/cri/mwsfsvr.c mwsfd_ExecSvrHndl
int mwsfd_ExecSvrHndl(MwsfdPly *ply) {
    void *sfd = ply->sfd;
    int used;

    MWSFSVR_SetHnMwplySvrFlg(ply, 1);
    used = ply->used;
    if (used != 1) {
        MWSFSVR_SetHnMwplySvrFlg(ply, 0);
        return 0;
    }
    mwsfsvr_cur_ply = ply;
    MWSFSVR_SetHnSfdSvrFlg(ply, 1);
    SFD_ExecOne(sfd);
    MWSFSVR_SetHnSfdSvrFlg(ply, 0);
    if (ply->stat == 0) {
        ply->execFlg = 0;
    } else {
        ply->execFlg = used;
        mwSfdExecDecSvrHndl(ply);
    }
    MWSFSVR_SetHnMwplySvrFlg(ply, 0);
    return SFD_IsHnSvrWait(sfd) != 1;
}

/* Marks whether the server is running. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_SetMwsfdSvrFlg
void MWSFSVR_SetMwsfdSvrFlg(int lock) {
    MWSFLIB_GetLibWorkPtr()->svrLock = lock;
}

/* Asks the server to stay out of a player, or takes that back. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_SetReqSvrBdrHn
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    ply->waitingSvr = sw;
    work->waitingSvr = sw;
}

/* Starts playback: with the input stream (SST) when the player has one, else Sofdec alone. */
void mwsfsvr_StartPlayback(MwsfdPly *ply) {
    if (ply->sst.created == 1) {
        mwsfsvr_SyncStartSst(ply);
    } else {
        mwsfsvr_StartSfd(ply);
    }
}
