// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_scan4.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define MWSFSEE_ChkSupply func_0015F7F8
#define mwlSfdExecDecSvrPlaying func_00163930
#define mwply_UpdateStat func_00163628
#define mwsfsvr_CheckStmErr func_00163A30
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163628 mwlSfdExecDecSvrPrep
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163930 mwlSfdExecDecSvrPlaying
#endif
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "cri/mwply.h"
#include "cri/cri_mwsfd.h"
#include "cri/sj.h"
#include "cri/string_2.h"
#include "cri/sfd.h"
#include "cri/adx_ps2.h"
#include "cri/lsc.h"
#include "cri/svm.h"
#include "libc/newlib_stdio.h"
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163A30 mwsfsvr_CheckStmErr
#define func_0015F7F8 MWSFSEE_ChkSupply
#endif

void mwply_UpdateStat(MwsfdPly *ply);

void mwlSfdExecDecSvrPlaying(MwsfdPly *ply);

void mwsfsvr_CheckStmErr(MwsfdPly *ply);

char D_00222150[48] = "E211141 MWSTM_ReqStart: can't start '%s'";

char mwply_lnk_err_msg[] = "E99072103 mwPlyStartXX: can't link stream";

// src: DW4 src/cri/mwsfsvr.c mwSfdExecDecSvrHndl
int mwSfdExecDecSvrHndl(MwsfdPly *ply)  {
    switch (ply->stat) {
    case 1:
        mwply_UpdateStat(ply);
        break;
    case 2:
        mwlSfdExecDecSvrPlaying(ply);
        break;
    case 0:
    case 3:
    case 4:
    default:
        break;
    }
    mwsfsvr_CheckStmErr(ply);
    MWSFSEE_ChkSupply(ply);
    return 0;
}

extern char mwply_lnk_err_msg[];
extern char D_00222150[];
int SFD_GetHnStat(void *sfd);
int mwsst_GetStat(MwsfdSst *sst);
void mwsst_Pause(MwsfdSst *sst, int on);
void mwSfdPause(MwsfdPly *ply, int on);
int SFD_SetConcatPlay(void *sfd);
void mwsfsvr_SyncStartSst(MwsfdPly *ply);
int mwsfsvr_StartStream(MwsfdPly *ply);

/* SFD prepared (state 3) and the SST input stopped or its SJ empty: starts SFD. */
// src: DW4 src/cri/mwsfsvr.c mwply_CheckPreparedSst
void mwsfsvr_SyncStartSst(MwsfdPly *ply) {
    MwsfdSst *sst = &ply->sst;
    int st = SFD_GetHnStat(ply->sfd);
    int sstStat = mwsst_GetStat(sst);

    if (st == 3) {
        if (sstStat == 2 || sst->sj->vtbl->getNumData(sst->sj, 1) == 0) {
            mwPlySfdStart(ply);
            if (ply->pause == 0) {
                mwSfdPause(ply, 0);
            }
            if (ply->linkReq == 1 && SFD_SetConcatPlay(ply->sfd) != 0) {
                MWSFSVM_Error(mwply_lnk_err_msg);
            }
            if (ply->pause == 0) {
                mwsst_Pause(sst, 0);
            }
        }
    }
}

/* Starts the read of the player's file range on its stream; 1, or -1 when the stream is in error or will not start. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_StartStm
int mwsfsvr_StartStream(MwsfdPly *ply) {
    SfdSj *sj;

    if (MWSTM_GetStat(ply->stm) == 2) {
        return -1;
    }
    sj = ply->sj;
    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
    MWSTM_SetFileRange(ply->stm, ply->fname, ply->stmDir, ply->stmOfst, ply->stmNsct);
    if (MWSTM_ReqStart(ply->stm) == -1) {
        ply->stat = 4;
        MWSFLIB_SetErrCode(-102);
        MWSFSVM_Error(D_00222150, ply->fname);
        ply->stmReq = 0;
        return -1;
    }
    MWSFCRE_SetSupplySj(ply);
    return 1;
}

int MWSFSVM_Lock(void);
void mwsfsvr_UnlockEtc(int lock);
void mwsfsvr_StartPlayback(MwsfdPly *ply);

/* The server's step for a player still preparing: starts the file read when one is waiting, starts playback, and
   marks the player prepared once its SFD handle is ready or playing. */
// src: GODHAND src/cod/00348d58.c mwlSfdExecDecSvrPrep
void mwlSfdExecDecSvrPrep(MwsfdPly *ply) {
    int pending = ply->stmReq;
    void *sfd = ply->sfd;
    int lock;
    int stat;

    if (pending == 1) {
        lock = MWSFSVM_Lock();
        if (mwsfsvr_StartStream(ply) == pending) {
            ply->stmReq = 0;
        }
        mwsfsvr_UnlockEtc(lock);
    }
    mwsfsvr_StartPlayback(ply);
    stat = SFD_GetHnStat(sfd);
    if (stat == 4 || stat == 6) {
        ply->stat = 2;
    }
}
