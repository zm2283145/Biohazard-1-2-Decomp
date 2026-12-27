// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfd_scan3.c */
/* CRI Sofdec player library: starting it, and the Sofdec library's error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/stdio_2.h"
#include "cri/string_2.h"
#include "cri/cri_adxt.h"

char mwsfd_ver_str[80] =
    "\nMWSFD/PS2EE Ver.2.88 Build:Jul 29 2003 15:13:55\n\0"
    "Append: GCC2096 SCE2800\n";

char D_00220AE8[40] = "E1122611 mwPlyInitSfdFx: iprm is NULL.";

char D_00220B10[40] = "E2005 mwPlyInitSfdFx: can't init GSC";

char D_00220B38[32] = "ERR20010421A : mwPlyInitSfdFx";

char D_00220B98[24] = "DATA ERROR(%08X)";

char D_00220BB0[24] = "DEC ERROR(%08X): ";

char D_00220BC8[56] = "SFD ERROR(%08X): width, height of cprm is short.";

char D_00220C00[96] = "SFD ERROR(%08X): Picture data size is large. Please increase MAXBPS of creation parameter.";

char D_00220C60[16] = "SFD ERROR(%08X)";

/* Clears the work area and takes over the caller's parameters, or without them the defaults: 59.94 Hz, display
   cycle 1, display latency 1, no decode server. */
// src: DW4 src/cri/mwsfd.c mwsflib_InitLibWork
void mwsflib_InitLibWork(MwsfdInitPrm *iprm) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdInitPrm *prm;

    memset(work, 0, sizeof(MwsfdWork));
    MWSFSVR_SetMwsfdSvrFlg(0);
    work->execLock = 0;
    prm = &work->prm;
    if (iprm != 0) {
        prm->vhz = iprm->vhz;
        prm->dispCycle = iprm->dispCycle;
        prm->dispLatency = iprm->dispLatency;
        prm->decSvr = iprm->decSvr;
    } else {
        prm->vhz = 59.94f;
        prm->dispCycle = 1;
        prm->dispLatency = 1;
        prm->decSvr = 0;
    }
    work->picUsrEnable = 1;
    work->waitSvrOnStart = 1;
}

extern char D_00220AE8[]; /* "E1122611 mwPlyInitSfdFx: iprm is NULL." */
extern char D_00220B10[]; /* "E2005 mwPlyInitSfdFx: can't init GSC" */
extern char D_00220B38[]; /* "ERR20010421A : mwPlyInitSfdFx" */
extern char *volatile D_0024AA38; /* match: volatile keeps its store before the MWSFSVM_Init call */
extern char mwsfd_ver_str[];
extern int mwsfd_init_cnt;
extern volatile int mwg_vcnt; /* the vertical-sync count: volatile, as the sync handler bumps it */
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);
void mwsflib_SetDefCond(MwsfdInitPrm *prm);
void mwsflib_LscErrFunc(void *obj, const char *msg);
int mwPlySfdInit(int arg);

/* Starts Sofdec once: the first call sets up the libraries, the work area, the sync count and the default
   conditions; later calls only count. The display latency is lowered by 2 in the caller's parameters. */
// src: DW4 src/cri/mwsfd.c mwPlyInitSfdFx
void mwPlyInitSfdFx(MwsfdInitPrm *iprm) {
    if (iprm == 0) {
        MWSFSVM_Error(D_00220AE8);
        return;
    }
    D_0024AA38 = mwsfd_ver_str;
    MWSFSVM_Init();
    iprm->dispLatency -= 2;
    if (iprm->dispLatency < 0) {
        iprm->dispLatency = 0;
    }
    if (mwsfd_init_cnt == 0) {
        ADXT_Init();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        if (MWSTM_InitStatic() != 0) {
            MWSFLIB_SetErrCode(-101);
            MWSFSVM_Error(D_00220B10);
        }
        mwsflib_InitLibWork(iprm);
        mwg_vcnt = 0;
        if (mwPlySfdInit((int)(iprm->vhz * 1000.0f + 0.5)) != 0) {
            MWSFSVM_Error(D_00220B38);
        }
        mwsfd_init_flag = 1;
        mwsflib_SetDefCond(iprm);
        LSC_Init();
        LSC_EntryErrFunc(mwsflib_LscErrFunc, 0);
        MWSFSFX_Init();
        mwsflib_SetSvrFunc(iprm);
    }
    mwsfd_init_cnt++;
}

extern int mwsfd_err_mwsfdhn;
extern int mwsfd_err_sfdhn;
extern int mwg_sfd_errcnt;
extern int mwg_sfd_errcode[];
extern char mwg_sfd_errstr[];
extern char D_00220B98[]; /* "DATA ERROR(%08X)" */
extern char D_00220BB0[]; /* "DEC ERROR(%08X): " */
extern char D_00220BC8[]; /* "SFD ERROR(%08X): width, height of cprm is short." */
extern char D_00220C00[]; /* "SFD ERROR(%08X): Picture data size is large. Please increase MAXBPS of ..." */
extern char D_00220C60[]; /* "SFD ERROR(%08X)" */
char *SFD_GetSceErrMessage(void *sfd);

/* The SFD error callback: keeps the player and SFD handles it was raised for and the code in the history, then
   reports the code with the text for it. */
// src: DW4 src/cri/mwsfd.c MWSFLIB_SfdErrFunc
void MWSFLIB_SfdErrFunc(void *obj, int code) {
    MwsfdPly *ply;
    void *sfd;
    char *msg = 0;

    if (obj != 0) {
        ply = obj;
        sfd = mwPlyGetSfdHn(ply);
        mwsfd_err_mwsfdhn = (int)ply;
        mwsfd_err_sfdhn = (int)sfd;
    } else {
        ply = 0;
        sfd = 0;
        mwsfd_err_mwsfdhn = (int)ply;
        mwsfd_err_sfdhn = (int)sfd;
    }
    if (code != 0) {
        mwg_sfd_errcode[mwg_sfd_errcnt] = code;
        if (mwg_sfd_errcnt < 15) {
            mwg_sfd_errcnt++;
        }
    }
    switch ((unsigned int)code) {
    case -3:
    case -2:
        sprintf(mwg_sfd_errstr, D_00220B98, code);
        break;
    case 0xff000f40:
        sprintf(mwg_sfd_errstr, D_00220BB0, 0xff000f40);
        if (sfd != 0) {
            msg = SFD_GetSceErrMessage(sfd);
        }
        if (msg != 0) {
            strncat(mwg_sfd_errstr, msg, 105);
        }
        break;
    case 0xff000f17:
    case 0xff000f18:
        sprintf(mwg_sfd_errstr, D_00220BC8, code);
        break;
    case 0xff000f1c:
        sprintf(mwg_sfd_errstr, D_00220C00, 0xff000f1c);
        break;
    default:
        sprintf(mwg_sfd_errstr, D_00220C60, code);
        break;
    }
    MWSFSVM_Error(mwg_sfd_errstr);
}
