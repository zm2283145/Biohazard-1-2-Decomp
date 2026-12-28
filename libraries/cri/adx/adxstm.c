// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxstm.c */
/* CRI ADX file streams (ADXSTM): taking a stream, its position, size and settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define adxstmf_nosj_cnt adxstm_sj_internal_error_cnt
#endif
#include "cri/adxstm_ob.h" /* Outbreak's layout */

extern int adxstmf_nrml_num;
extern int adxstmf_rtim_ofst;
extern int adxstmf_rtim_num;
extern int adxstm_max_retry;
extern int adxstmf_nosj_cnt;

unsigned int adxstmf_nrml_ofst[4] = {
    0x00000000U, 0x00000010U, 0x00000010U, 0x00000018U,
};

unsigned int adxstmf_execsvr_flg[4] = {
    0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
};

/* Sets how many of the handles are for normal streams. */
// src: DW4 src/cri/adxstm.c ADXT_SetupRtimeNumStm
void ADXT_SetupRtimeNumStm(int num) {
    adxstmf_nrml_num = num;
}

/* Reserves the last `num` handles of the table for real-time streams. */
// src: DW4 src/cri/adxstm.c ADXSTMF_SetRtimNum
void ADXSTMF_SetRtimNum(int num) {
    adxstmf_rtim_ofst = ADXSTM_MAX_OBJ - num;
    adxstmf_rtim_num = num;
}

/* Empty. */
// src: DW4 src/cri/adxstm.c ADXSTM_Reset
void ADXSTM_Reset(void) {
}

/* Empty: there is nothing to end. */
// src: DW4 src/cri/adxstm.c ADXSTM_Finish
void ADXSTM_Finish(void) {
}

/* Takes a stream that reads into sj: a normal handle for under 256 sectors at a time, a real-time handle for more. */
// src: DW4 src/cri/adxstm.c ADXSTM_Create
AdxStmObj *ADXSTM_Create(SfdSj *sj, int maxsct) {
    AdxStmObj *stm;

    if (maxsct < 256) {
        stm = ADXSTMF_CreateCvfs(0, 0, 0, sj);
    } else {
        stm = ADXSTMF_CreateCvfsRt(0, 0, 0, sj);
    }
    return stm;
}

/* Counts an error found in a stream joint. */
// src: DW4 src/cri/adxstm.c adxstm_sj_internal_error
void adxstm_sj_internal_error(void) {
    adxstmf_nosj_cnt++;
}

/* The stream's position in *nsct; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetCurSct
int ADXSTM_GetCurSct(AdxStmObj *stm, int *nsct) {
    *nsct = ADXSTM_Tell(stm);
    return 1;
}

/* The joint the stream reads into. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetSj
SfdSj *ADXSTM_GetSj(AdxStmObj *stm) {
    return stm->sj;
}

/* The size of the part of the file the stream reads, in bytes. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFileLen
int ADXSTM_GetFileLen(AdxStmObj *stm) {
    return stm->fsize;
}

/* The state of the open file, from the CRI file system. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetCvdfsStat
void ADXSTM_GetCvdfsStat(AdxStmObj *stm, int *stat) {
    *stat = cvFsGetStat(stm->fd);
}

/* PS2 discs have no frame address to report. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFad
int ADXSTM_GetFad(AdxStmObj *stm, int *fad) {
    *fad = 0;
    return 1;
}

/* The size of a file in sectors, rounded up, asked by name; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFsizeSct
int ADXSTM_GetFsizeSct(const char *fname, int *nsct) {
    int nbyte = cvFsGetFileSize(fname);
    int n = nbyte / ADXSTM_SCT_LEN;

    *nsct = n;
    if (nbyte - n * ADXSTM_SCT_LEN > 0) {
        *nsct = n + 1;
    }
    return 1;
}

/* The size of a file in bytes, asked by name; returns 1. */
// src: DW4 src/cri/adxstm.c ADXSTM_GetFsizeByte
int ADXSTM_GetFsizeByte(const char *fname, int *nbyte) {
    *nbyte = cvFsGetFileSize(fname);
    return 1;
}

/* Sets the sector of the file the stream starts from and goes back to its start. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetOfst
void ADXSTM_SetOfst(AdxStmObj *stm, int ofst) {
    stm->fofst = ofst;
    ADXSTM_Seek(stm, 0);
}

/* Sets how often a failed read is tried again. */
// src: DW4 src/cri/adxstm.c ADXT_SetNumRetry
void ADXT_SetNumRetry(int num) {
    adxstm_max_retry = num;
}
