// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_StopNw.c */
/* CRI ADXF: stopping a read without waiting.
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


void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);

char D_0021BD30[40] = "E2092301:'adxf' is NULL.(ADXF_StopNw)";

char D_0021BD58[48] = "E2092302:'adxf->stm' is NULL.(ADXF_StopNw)";

/* Asks the read to stop and does not wait; the server step notes when it has. Returns as ADXF_Stop. */
// src: DW4 src/cri/adxf.c ADXF_StopNw
int ADXF_StopNw(AdxfHandle *adxf) {
    adxf_SetCmdHstry(7, 0, (int)adxf, -1, -1);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BD30 /* "E2092301:'adxf' is NULL.(ADXF_StopNw)" */);
        return -3;
    }
    if (adxf->stat != 1) {
        if (adxf->stat == 3) {
            adxf->stat = 1;
        } else {
            if (adxf->stm == 0) {
                ADXERR_CallErrFunc1(D_0021BD58 /* "E2092302:'adxf->stm' is NULL.(ADXF_StopNw)" */);
                return -1;
            }
            ADXSTM_StopNw(adxf->stm);
            adxf->stopnw = 1;
            adxf_SetCmdHstry(7, 1, (int)adxf, -1, -1);
        }
    }
    return adxf->ofst;
}
