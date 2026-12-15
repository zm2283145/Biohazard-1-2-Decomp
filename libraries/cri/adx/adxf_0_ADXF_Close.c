// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Close.c */
/* CRI ADXF: closing a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/string_2.h"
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

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);

/* Closes a file: stops its read, frees its stream and clears the handle. */
// src: DW4 src/cri/adxf.c ADXF_Close
void ADXF_Close(AdxfHandle *adxf) {
    void *stm;
    adxf_SetCmdHstry(3, 0, (int)adxf, -1, -1);
    if (adxf != 0) {
        if (adxf->stat == 2) {
            ADXF_Stop(adxf);
        }
        stm = adxf->stm;
        if (stm != 0) {
            adxf->used = 0;
            adxf->stm = 0;
            ADXSTM_ReleaseFile(stm);
            ADXSTM_Destroy(stm);
        }
        memset(adxf, 0, sizeof(AdxfHandle));
        adxf_SetCmdHstry(3, 1, (int)adxf, -1, -1);
    }
}
