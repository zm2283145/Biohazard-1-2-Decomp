// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_CloseSjStm.c */
/* CRI ADXF: freeing the stream joint of a read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#define adxf_dcache_sw adxf_ocbi_fg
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

extern int adxf_dcache_sw;

/* Frees the stream joint ADXF_ReadNw32 made; a joint of the caller's stays. */
// src: DW4 src/cri/adxf.c adxf_CloseSjStm
void adxf_CloseSjStm(AdxfHandle *adxf) {
    SfdSj *sj;
    if (adxf->sj != 0 && adxf->sjflag == 0) {
        if (adxf_dcache_sw == 1) {
            ADXF_Ocbi(adxf->buf, adxf->bsize);
        }
        sj = adxf->sj;
        adxf->sj = 0;
        sj->vtbl->destroy(sj);
    }
}
