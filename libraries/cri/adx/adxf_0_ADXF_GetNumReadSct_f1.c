// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > adx > adxf_0_ADXF_GetNumReadSct_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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

char D_0021BE60[48] = "E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)";

/* Returns how many sectors the handle has read, or -3 without a handle. */
// src: DW4 src/cri/adxf.c ADXF_GetNumReadSct
int ADXF_GetNumReadSct(AdxfHandle *adxf)  {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BE60 /* "E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)" */);
        return -3;
    }
    return adxf->rdsct;
}
