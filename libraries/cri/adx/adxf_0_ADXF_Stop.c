// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Stop.c */
/* CRI ADXF: stopping a read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxcrs.h"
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
void adxf_CloseSjStm(AdxfHandle *adxf);

char D_0021BCD8[40] = "E9040822:'adxf' is NULL.(ADXF_Stop)";

char D_0021BD00[48] = "E9040823:'adxf->stm' is NULL.(ADXF_Stop)";

/* Stops the read and waits until it has stopped. Returns the read position; negative, after an error report, without
   a handle or a stream. */
// src: DW4 src/cri/adxf.c ADXF_Stop
int ADXF_Stop(AdxfHandle *adxf) {
    adxf_SetCmdHstry(5, 0, (int)adxf, -1, -1);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BCD8 /* "E9040822:'adxf' is NULL.(ADXF_Stop)" */);
        return -3;
    }
    if (adxf->stat != 1) {
        if (adxf->stat == 3) {
            adxf->stat = 1;
        } else {
            if (adxf->stm == 0) {
                ADXERR_CallErrFunc1(D_0021BD00 /* "E9040823:'adxf->stm' is NULL.(ADXF_Stop)" */);
                return -1;
            }
            ADXSTM_Stop(adxf->stm);
            ADXCRS_Lock();
            adxf->rdsct = ADXSTM_Tell(adxf->stm) - adxf->ofst;
            adxf_CloseSjStm(adxf);
            adxf->stat = 1;
            ADXCRS_Unlock();
            adxf_SetCmdHstry(5, 1, (int)adxf, -1, -1);
        }
    }
    return adxf->ofst;
}
