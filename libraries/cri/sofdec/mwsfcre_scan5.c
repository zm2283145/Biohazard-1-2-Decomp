// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan5.c */
/* CRI Sofdec player, creation: making a player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#define mwply_vtbl mwsfd_if
#define E1122612_mwPlyCreateSofdec_cprm_is_NULL D_002205D0
#define W2000_mwPlyCreateSofdec_cant_create_handle D_00220600
#define E2053006_mwPlyCreateSofdec_Didnt_set_malloc_free D_00220630
#define E2012_mwPlyCreate_cant_create_SFD D_00220670
#define E2013_mwPlyCreate_cant_create_SJ D_00220698
#define E2020_mwPlyCreate_cant_create_SJ D_002206C0
#define E201185_cant_create_SfxHn D_002206E8
#define E201212_mwPlyCreate_cant_set_AddInfSJ D_00220708
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

extern MwsfdPlyVtbl mwply_vtbl;
const char E1122612_mwPlyCreateSofdec_cprm_is_NULL[] = "E1122612 mwPlyCreateSofdec : cprm is NULL.";
const char W2000_mwPlyCreateSofdec_cant_create_handle[] = "W2000 mwPlyCreateSofdec:can't create handle";
const char E2053006_mwPlyCreateSofdec_Didnt_set_malloc_free[] =
    "E2053006 mwPlyCreateSofdec: Didn't set malloc/free func.";
const char E2012_mwPlyCreate_cant_create_SFD[] = "E2012 mwPlyCreate:can't create SFD";
const char E2013_mwPlyCreate_cant_create_SJ[] = "E2013 mwPlyCreate:can't create SJ";
const char E2020_mwPlyCreate_cant_create_SJ[] = "E2020 mwPlyCreate:can't create SJ";
const char E201185_cant_create_SfxHn[] = "E201185: can't create SfxHn";
const char E201212_mwPlyCreate_cant_set_AddInfSJ[] = "E201212 mwPlyCreate: can't set AddInfSJ";
int mwsfcre_CheckCprm(MwsfdCreInf *cprm);
int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm);
void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm);
void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm);
void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply);
void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *inBuf, int *f1, int *xBuf, int *mpv0, int *mpv1, int *mpv2);
SfdSj *mwsfcre_CreateSj(MwsfdPly *ply);
int mwsfcre_MallocCompoWork(MwsfdPly *ply);
struct LscObj *LSC_Create(SfdSj *sj);
void LSC_SetStmHndl(struct LscObj *lsc, void *stm);
void MWSFCRE_SetCondSfd(MwsfdPly *ply, MwsfdCreInf *cprm, int dispCycle, int dispLatency);
void MWSFTAG_InitTagInf(void *hn);

#ifndef VERSION_F2
int mwSfdGetOutVol();
#endif
int mwPlyExecSvrHndl();
int mwSfdGetOutPan();
int mwSfdGetStat();
void mwPlyStartFname();
void mwSfdGetTime();
void mwSfdSetOutPan();
void mwSfdSetOutVol();
void mwSfdStartMem();
void mwSfdStop();
void mwsfsvr_VsyncProc();
#ifdef VERSION_F2
void func_001601B8();
#endif

#ifdef VERSION_F2
MwsfdPlyVtbl mwsfd_if = {
    { 0, 0, 0 },
    (void (*)(void))mwsfsvr_VsyncProc,
    (int (*)(MwsfdPly *ply))mwPlyExecSvrHndl,
    (void (*)(MwsfdPly *ply))mwSfdDestroy,
    (void (*)(MwsfdPly *ply, char *fname))mwPlyStartFname,
    (void (*)(MwsfdPly *ply))mwSfdStop,
    (int (*)(MwsfdPly *ply))mwSfdGetStat,
    (void (*)(MwsfdPly *ply, int *count, int *unit))mwSfdGetTime,
    (void (*)(MwsfdPly *ply, int sw))mwSfdPause,
    (void (*)(MwsfdPly *ply, int vol))mwSfdSetOutVol,
    (int (*)(MwsfdPly *ply))func_001601B8,
    (void (*)(MwsfdPly *ply, int channel, int pan))mwSfdSetOutPan,
    (int (*)(MwsfdPly *ply, int channel))mwSfdGetOutPan,
    (void (*)(MwsfdPly *ply, SfdSj *sj))mwSfdStartSj,
    (void (*)(MwsfdPly *ply, char *buf, int size))mwSfdStartMem,
};
#else
MwsfdPlyVtbl mwsfd_if = {
    { 0, 0, 0 },
    (void (*)(void))mwsfsvr_VsyncProc,
    (int (*)(MwsfdPly *ply))mwPlyExecSvrHndl,
    (void (*)(MwsfdPly *ply))mwSfdDestroy,
    (void (*)(MwsfdPly *ply, char *fname))mwPlyStartFname,
    (void (*)(MwsfdPly *ply))mwSfdStop,
    (int (*)(MwsfdPly *ply))mwSfdGetStat,
    (void (*)(MwsfdPly *ply, int *count, int *unit))mwSfdGetTime,
    (void (*)(MwsfdPly *ply, int sw))mwSfdPause,
    (void (*)(MwsfdPly *ply, int vol))mwSfdSetOutVol,
    (int (*)(MwsfdPly *ply))mwSfdGetOutVol,
    (void (*)(MwsfdPly *ply, int channel, int pan))mwSfdSetOutPan,
    (int (*)(MwsfdPly *ply, int channel))mwSfdGetOutPan,
    (void (*)(MwsfdPly *ply, SfdSj *sj))mwSfdStartSj,
    (void (*)(MwsfdPly *ply, char *buf, int size))mwSfdStartMem,
};
#endif

/* Creates a movie player: finds a free handle, builds its Sofdec decoder, stream joints, stream manager, command
   list, effects and tag handles, and returns it (null with the reason printed when any step fails). The same code as
   DW4's mwPlyCreateSofdec; Outbreak's sets less (no sprite callback, picture log or sync flag). */
// src: DW4 src/cri/mwsfcre.c mwPlyCreateSofdec
MwsfdPly *mwPlyCreateSofdec(MwsfdCreInf *cprm) {
    MwsfdWork *work;
    MwsfdInitPrm *prm;
    MwsfdPly *ply;
    void *sfd;
    int sjb;
    int sib;
    int vib;
    int aib;
    int adxibuf;
    int adxwk;
    int i;
    struct SfxHn *sfx;

    if (cprm == 0) {
        MWSFSVM_Error(E1122612_mwPlyCreateSofdec_cprm_is_NULL);
        return 0;
    }
    if (mwsfcre_CheckCprm(cprm) != 1) {
        return 0;
    }
    work = MWSFLIB_GetLibWorkPtr();
    prm = &work->prm;
    for (i = 0; i < MWSFD_NPLY; i++) {
        ply = &work->ply[i];
        /* match: read as volatile; a plain read turns the index and the pointer into other loop counters. */
        if (*(volatile int *)&ply->used == 0) {
            break;
        }
    }
    if (i == MWSFD_NPLY) {
        MWSFLIB_SetErrCode(-11);
        MWSFSVM_Error(W2000_mwPlyCreateSofdec_cant_create_handle);
        return 0;
    }
    if (mwsfcre_IsOkUsrMalloc(cprm) == -1) {
        MWSFSVM_Error(E2053006_mwPlyCreateSofdec_Didnt_set_malloc_free);
        return 0;
    }
    if (ply != 0) {
        memset(ply, 0, sizeof(MwsfdPly));
    }
    mwsfcre_InitMemMng(ply, cprm);
    ply->cre = *cprm;
    sfd = mwsfcre_CreateSfd(ply, cprm);
    ply->sfd = sfd;
    if (sfd == 0) {
        MWSFSVM_Error(E2012_mwPlyCreate_cant_create_SFD);
        mwSfdDestroy(ply);
        return 0;
    }
    mwsfcre_AttachPicUsrBuf(ply);
    mwsfcre_CalcWorkStmBuf(cprm, &sjb, &sib, &vib, &aib, &adxibuf, &adxwk);
    MWSFCRE_SetCondSfd(ply, cprm, prm->dispCycle, prm->dispLatency);
    ply->defSj = mwsfcre_CreateSj(ply);
    if (ply->defSj == 0) {
        MWSFSVM_Error(E2013_mwPlyCreate_cant_create_SJ);
        mwSfdDestroy(ply);
        return 0;
    }
    ply->memSj = SJMEM_Create(0, 0);
    if (ply->memSj == 0) {
        MWSFSVM_Error(E2020_mwPlyCreate_cant_create_SJ);
        mwSfdDestroy(ply);
        return 0;
    }
    ply->sjbSize = sjb;
    ply->vtbl = &mwply_vtbl;
    ply->rsvMade = 1;
    ply->execFlg = 0;
    ply->stat = MWSFD_STAT_STOP;
    ply->compoMode = cprm->addInfMode;
    if (SFD_GetTrHn(sfd, 3, (int *)&ply->adxt) != 0) {
        ply->adxt = 0;
    }
    ply->rsvMade2 = 1;
    ply->linkReq = 0;
    ply->linkPrev = 0;
    ply->pause = 0;
    ply->pad119 = 0;
    ply->waitingSvr = 0;
    MWSFSVR_SetHnMwplySvrFlg(ply, 0);
    MWSFSVR_SetHnSfdSvrFlg(ply, 0);
    ply->frmSync = 0;
    ply->numSkipDisp = 0;
    ply->stm = MWSTM_Create(ply->defSj);
    if (ply->stm == 0) {
        mwSfdDestroy(ply);
        return 0;
    }
    MWSFPLY_SetFlowLimit(ply);
    ply->lsc = LSC_Create(ply->defSj);
    ply->nEntry = 0;
    LSC_SetStmHndl(ply->lsc, ply->stm);
    if (mwsfcre_MallocCompoWork(ply) == -1) {
        mwSfdDestroy(ply);
        return 0;
    }
    sfx = MWSFSFX_Create((int)ply->sfxWork, ply->sfxWorkSize, cprm->maxWidth, cprm->maxHeight);
    if (sfx == 0) {
        MWSFSVM_Error(E201185_cant_create_SfxHn);
        mwSfdDestroy(ply);
        return 0;
    }
    ply->sfx = sfx;
    MWSFSFX_SetCompoMode(ply, ply->cre.addInfMode);
    ply->addInfSj = MWSFTAG_CreateAinfSj(ply);
    if (MWSFTAG_SetAinfSj(ply) != 0) {
        MWSFSVM_Error(E201212_mwPlyCreate_cant_set_AddInfSJ);
        mwSfdDestroy(ply);
        return 0;
    }
    MWSFTAG_InitTagInf(ply);
    ply->used = 1;
    return ply;
}
