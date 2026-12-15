// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_read_sj32.c */
/* CRI ADXF: starting a read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxcrs.h"

struct AdxfHandle {
    signed char used;
    signed char stat;
    signed char sjflag;
    signed char stopnw;
    AdxStmObj *stm;
    SfdSj *sj;
    int fsize_sct;
    int fsize_byte;
    int ofst;
    int rqsct_ofst;
    int rqsct;
    int rdsct;
    void *buf;
    int bsize;
    int rqrdsct;
    int skpsct;
    void *dir;
    const char *fname;
    int stm_ofst;
    int stm_nsct;
};

/* Starts reading nsct sectors, or as many as the file still has, into sj. Returns how many. */
// src: DW4 src/cri/adxf.c adxf_read_sj32
int adxf_read_sj32(AdxfHandle *adxf, int nsct, SfdSj *sj) {
    int remaining;
    int count;
    if (ADXSTM_GetStat(adxf->stm) != 1) {
        ADXSTM_Stop(adxf->stm);
    }
    ADXCRS_Lock();
    remaining = adxf->fsize_sct - adxf->ofst;
    adxf->rdsct = 0;
    if (nsct < remaining) {
        remaining = nsct;
    }
    adxf->rqsct_ofst = adxf->skpsct + adxf->ofst;
    adxf->rqsct = remaining;
    if (remaining == 0) {
        adxf->stat = 3;
        count = 0;
    } else {
        ADXSTM_SetEos(adxf->stm, -1);
        ADXSTM_SetSj(adxf->stm, sj);
        ADXSTM_SetReqRdSize(adxf->stm, adxf->rqrdsct);
        adxf->stat = 2;
        adxf->stopnw = 0;
        ADXSTM_SetPause(adxf->stm, 0);
        ADXSTM_Seek(adxf->stm, adxf->ofst);
        ADXSTM_Start2(adxf->stm, adxf->rqsct);
        count = adxf->rqsct;
    }
    ADXCRS_Unlock();
    return count;
}
