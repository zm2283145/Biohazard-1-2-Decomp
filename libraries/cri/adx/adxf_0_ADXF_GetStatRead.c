// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetStatRead.c */
/* CRI ADXF: whether a read is running.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"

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

/* Whether the file's stream has a read running; 0 without a handle or a stream. */
// src: DW4 src/cri/adxf.c ADXF_GetStatRead
int ADXF_GetStatRead(AdxfHandle *adxf) {
    if (adxf == 0) {
        return 0;
    }
    if (adxf->stm == 0) {
        return 0;
    }
    return ADXSTM_GetReadFlg(adxf->stm);
}
