// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetNumReqSct.c */
/* CRI ADXF: the sectors asked for.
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

char D_0021BE30[48] = "E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)";

/* How many sectors the read asked for and, in *ofst, where it starts; -3, after an error report, without a handle. */
// src: DW4 src/cri/adxf.c ADXF_GetNumReqSct
int ADXF_GetNumReqSct(AdxfHandle *adxf, int *ofst) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BE30 /* "E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)" */);
        *ofst = 0;
        return -3;
    }
    *ofst = adxf->rqsct_ofst;
    return adxf->rqsct;
}
