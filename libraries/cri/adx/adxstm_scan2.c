// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxstm_scan2.c */
/* CRI ADX file streams (ADXSTM): letting a file go, the state, stopping and the read settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c. */
/* likely: these names (high; DW4's handle members and the order of its functions) */
#define ADXSTM_IsOpenedFile get_CRI_file_stream_owned_open_file_flag
#define ADXSTM_GetPause get_CRI_file_stream_pause_request_byte_candidate
#define ADXSTM_SetRdSct set_CRI_file_stream_length_from_sector_count
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/svm.h"
#include "cri/cri_adxt.h"
#include "cri/adxcrs.h"

/* Stops the stream and asks the server to close its file, without waiting. */
// src: DW4 src/cri/adxstm.c ADXSTM_ReleaseFileNw
void ADXSTM_ReleaseFileNw(AdxStmObj *stm) {
    signed char opened;

    ADXSTM_StopNw(stm);
    SVM_Lock();
    opened = stm->opened;
    if (opened == 1) {
        stm->close_req = opened;
    }
    stm->open_req = 0;
    SVM_Unlock();
}

/* Stops the stream and waits until its file is closed. */
// src: DW4 src/cri/adxstm.c ADXSTM_ReleaseFile
void ADXSTM_ReleaseFile(AdxStmObj *stm) {
    ADXSTM_Stop(stm);
    ADXSTM_ReleaseFileNw(stm);
    while (stm->opened != 0) {
        ADXT_ExecFsSvr();
    }
}

/* The stream's state (AdxStmStat). */
// src: DW4 src/cri/adxstm.c ADXSTM_GetStat
int ADXSTM_GetStat(AdxStmObj *stm) {
    return stm->stat;
}

/* The next sector to read; 0 without an open file. */
// src: DW4 src/cri/adxstm.c ADXSTM_Tell
int ADXSTM_Tell(AdxStmObj *stm) {
    if (stm->fd == 0) {
        return 0;
    }
    return stm->curpos;
}

/* Clears the read counts and sets the stream to reading, or to its end when the file is empty. */
// src: DW4 src/cri/adxstm.c adxstm_start_sub
void adxstm_start_sub(AdxStmObj *stm) {
    stm->rdbyte = 0;
    stm->rtrycnt = 0;
    if (stm->fsize == 0) {
        stm->stat = ADXSTM_STAT_READEND;
    } else {
        stm->stat = ADXSTM_STAT_READ;
    }
    stm->rdflg = 0;
    stm->rdck.data = 0;
    stm->rdck.len = 0;
    stm->start_req = 1;
}

/* A stream with a read in flight stops once the read ends; any other stops at once. */
// src: DW4 src/cri/adxstm.c ADXSTM_StopNw
void ADXSTM_StopNw(AdxStmObj *stm) {
    SVM_Lock();
    if (stm->stat == ADXSTM_STAT_READ && stm->rdflg == 1) {
        stm->stop_req = 1;
        if (stm->start_req == 1) {
            stm->start_req = 0;
        }
    } else {
        stm->stat = ADXSTM_STAT_STOP;
    }
    SVM_Unlock();
}

/* Registers the function that is called at the end sector (ADXSTM_SetEos). */
// src: DW4 src/cri/adxstm.c ADXSTM_EntryEosFunc
void ADXSTM_EntryEosFunc(AdxStmObj *stm, void (*func)(void *obj), void *obj) {
    stm->eosfunc = func;
    stm->eosobj = obj;
}

/* How full the joint may be when a read starts, and the most one read takes, in bytes; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetBufSize
int ADXSTM_GetBufSize(AdxStmObj *stm, int *min, int *max) {
    *min = stm->minrdsz;
    *max = stm->maxrdsz;
    return 1;
}

/* Sets how full the joint may be when a read starts, and the most one read takes, in bytes; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetBufSize
int ADXSTM_SetBufSize(AdxStmObj *stm, int min, int max) {
    stm->minrdsz = min;
    stm->maxrdsz = max;
    return 1;
}

/* Sets how many sectors one read takes at most; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetReqRdSize
int ADXSTM_SetReqRdSize(AdxStmObj *stm, int nsct) {
    stm->reqrdsct = nsct;
    return 1;
}

/* Pauses the reading (1) or lets it go on (0). */
// src: DW4 src/cri/adxstm.c ADXSTM_SetPause
void ADXSTM_SetPause(AdxStmObj *stm, int sw) {
    stm->pause = sw;
}

/* Sets the joint the stream reads into, and takes its size as the size of a read. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetSj
void ADXSTM_SetSj(AdxStmObj *stm, SfdSj *sj) {
    int n;

    stm->sj = sj;
    ADXCRS_Lock();
    n = sj->vtbl->getNumData(sj, 0);
    stm->buflen = n + sj->vtbl->getNumData(sj, 1);
    ADXCRS_Unlock();
    stm->minrdsz = stm->maxrdsz = stm->buflen;
}

/* Whether the stream's file is open. */
int ADXSTM_IsOpenedFile(AdxStmObj *stm) {
    return stm->opened;
}

/* Whether the reading is paused. */
int ADXSTM_GetPause(AdxStmObj *stm) {
    return stm->pause;
}

/* Sets the length of the part of the file the stream reads, in sectors. */
void ADXSTM_SetRdSct(AdxStmObj *stm, int nsct) {
    stm->fsize = nsct << 11;
}
