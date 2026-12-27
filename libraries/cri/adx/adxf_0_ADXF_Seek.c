// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Seek.c */
/* CRI ADXF: moving the read position.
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

char D_0021BD88[40] = "E9040825:'adxf' is NULL.(ADXF_Seek)";

char D_0021BDB0[40] = "E9040826:'type' is illigal.(ADXF_Seek)";

/* Moves the read position by ofst sectors from the start (whence 0), from where it is (1) or from the end (2), and
   keeps it inside the file. Stops a running read. Returns the position; -3, after an error report, for a bad
   argument. */
// src: DW4 src/cri/adxf.c ADXF_Seek
int ADXF_Seek(AdxfHandle *adxf, int ofst, int whence) {
    adxf_SetCmdHstry(6, 0, (int)adxf, ofst, whence);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BD88 /* "E9040825:'adxf' is NULL.(ADXF_Seek)" */);
        return -3;
    }
    if (adxf->stat == 2) {
        ADXF_Stop(adxf);
    }
    if (whence == 0) {
        adxf->ofst = ofst;
    } else if (whence == 1) {
        adxf->ofst = adxf->ofst + ofst;
    } else if (whence == 2) {
        adxf->ofst = adxf->fsize_sct + ofst;
    } else {
        ADXERR_CallErrFunc1(D_0021BDB0 /* "E9040826:'type' is illigal.(ADXF_Seek)" */);
        return -3;
    }
    if (adxf->ofst < 0) {
        adxf->ofst = 0;
    } else if (adxf->fsize_sct < adxf->ofst) {
        adxf->ofst = adxf->fsize_sct;
    }
    adxf_SetCmdHstry(6, 1, (int)adxf, ofst, whence);
    return adxf->ofst;
}
