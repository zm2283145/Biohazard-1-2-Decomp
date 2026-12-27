// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_SetReqRdSct.c */
/* CRI ADXF: the size of one read request.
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

char D_0021BF08[48] = "E0041201:state is reading(ADXF_SetReqRdSct)";

/* Sets how many sectors one read request takes; not while a read is running. */
// src: DW4 src/cri/adxf.c ADXF_SetReqRdSct
void ADXF_SetReqRdSct(AdxfHandle *adxf, int rqrdsct) {
    if (adxf->stat == 2) {
        ADXERR_CallErrFunc1(D_0021BF08 /* "E0041201:state is reading(ADXF_SetReqRdSct)" */);
        return;
    }
    adxf->rqrdsct = rqrdsct;
}
