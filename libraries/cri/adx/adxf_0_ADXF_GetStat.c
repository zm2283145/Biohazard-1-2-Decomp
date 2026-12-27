// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetStat.c */
/* CRI ADXF: the state of a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxerrs.h"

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

extern char D_0021BE90[];

#ifndef VERSION_F2
char D_0021BE90[40] = "E9040832:'adxf' is NULL.(ADXF_GetStat)";
#endif

/* The file's state; -3, after an error report, without a handle. */
// src: DW4 src/cri/adxf.c ADXF_GetStat
int ADXF_GetStat(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BE90 /* "E9040832:'adxf' is NULL.(ADXF_GetStat)" */);
        return -3;
    }
    return adxf->stat;
}
