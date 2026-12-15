// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan.c */
/* CRI ADX file streams (ADXSTM): giving a stream its file, starting, stopping and the server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c. */
#define adxstmf_svr_busy adxstmf_execsvr_flg
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/cri_adxt.h"
#include "cri/adxcrs.h"

extern volatile int adxstmf_svr_busy;
extern AdxStmObj adxstmf_obj[ADXSTM_MAX_OBJ];

void adxstm_start_sub(AdxStmObj *stm);
void ADXSTMF_ExecHndl(AdxStmObj *stm);

/* Clears the stream handles; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_Init
int ADXSTM_Init(void) {
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

/* Stops a stream, lets its file go and frees it. */
// src: DW4 src/cri/adxstm.c ADXSTM_Destroy
void ADXSTM_Destroy(AdxStmObj *stm) {
    if (stm != 0) {
        ADXSTM_Stop(stm);
        ADXSTM_ReleaseFile(stm);
        stm->used = 0;
        memset(stm, 0, sizeof(AdxStmObj));
    }
}

/* Gives the stream its file and waits until the server has opened it. */
// src: DW4 src/cri/adxstm.c ADXSTM_BindFile
void ADXSTM_BindFile(AdxStmObj *stm, const char *fname, void *dir, int ofst, int nsct) {
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    do {
        ADXT_ExecFsSvr();
    } while (stm->open_req != 0);
}

/* Starts reading from the position to the end; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_Start
int ADXSTM_Start(AdxStmObj *stm) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = ADXSTM_NO_MAXSCT;
    ADXCRS_Unlock();
    return 1;
}

/* Starts reading up to sector maxsct; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_Start2
int ADXSTM_Start2(AdxStmObj *stm, int maxsct) {
    ADXCRS_Lock();
    adxstm_start_sub(stm);
    stm->maxsct = maxsct;
    ADXCRS_Unlock();
    return 1;
}

/* Stops the stream and waits until it has stopped. */
// src: DW4 src/cri/adxstm.c ADXSTM_Stop
void ADXSTM_Stop(AdxStmObj *stm) {
    ADXSTM_StopNw(stm);
    do {
        ADXT_ExecFsSvr();
    } while (stm->stat != ADXSTM_STAT_STOP || stm->rdck.data != 0);
}

/* One server step of every stream in use, unless a pass is running already. */
// src: DW4 src/cri/adxstm.c ADXSTM_ExecServer
void ADXSTM_ExecServer(void) {
    int i;

    if (SVM_TestAndSet((int *)&adxstmf_svr_busy) != 0) {
        for (i = 0; i < ADXSTM_MAX_OBJ; i++) {
            if (adxstmf_obj[i].used == 1) {
                ADXSTMF_ExecHndl(&adxstmf_obj[i]);
            }
        }
        adxstmf_svr_busy = 0;
    }
}

/* Opens the bound file now, running the server step on this stream until the open is done. */
// src: DW4 src/cri/adxstm.c ADXSTM_OpenCvfs
void ADXSTM_OpenCvfs(AdxStmObj *stm) {
    if (stm->fname != 0 && stm->fd == 0) {
        stm->open_req = 1;
        do {
            if (SVM_TestAndSet((int *)&adxstmf_svr_busy) == 1) {
                ADXSTMF_ExecHndl(stm);
                adxstmf_svr_busy = 0;
            }
        } while (stm->open_req != 0);
    }
}
