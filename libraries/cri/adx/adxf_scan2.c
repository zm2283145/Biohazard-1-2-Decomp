// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_scan2.c */
/* CRI ADXF: the size of a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/cri_adxf.h"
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

char D_0021BE00[48] = "E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)";

/* The file's size in whole sectors; opens the file first when the size is not known yet. -3, after an error report,
   without a handle, and -5 when the size cannot be found. */
// src: DW4 src/cri/adxf.c ADXF_GetFsizeSct
int ADXF_GetFsizeSct(AdxfHandle *adxf) {
    int sct;

    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_0021BE00 /* "E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)" */);
        return -3;
    }
    if (adxf->fsize_sct > 0xFFFFE) {
        ADXSTM_OpenCvfs(adxf->stm);
        if (ADXSTM_GetStat(adxf->stm) == 4) {
            return -5;
        }
    }
    sct = ADXSTM_GetFileLen(adxf->stm) / 2048;
    adxf->fsize_sct = sct;
    if (sct > 0xFFFFE) {
        return -5;
    }
    return sct;
}

/* The file's size in bytes, as whole sectors. */
// src: DW4 src/cri/adxf.c ADXF_GetFsizeByte
int ADXF_GetFsizeByte(AdxfHandle *adxf) {
    /* @bug: an error code (-3 or -5) comes back multiplied by 2048. */
    return ADXF_GetFsizeSct(adxf) << 11;
}
