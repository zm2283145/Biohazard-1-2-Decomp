// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_scan.c */
/* CRI ADXF: giving a handle its file.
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

char D_0021BB38[56] = "E9081901:illigal parameter fname=null.(ADXF_Open)";

/* Gives a handle its file and reads the size; the sectors are counted without a last part of one. -1 without a name
   or when the file does not open. */
// src: DW4 src/cri/adxf.c adxf_SetFileInfoEx
int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir) {
    int size;
    if (fname == 0) {
        ADXERR_CallErrFunc1(D_0021BB38 /* "E9081901:illigal parameter fname=null.(ADXF_Open)" */);
        return -1;
    }
    adxf->dir = dir;
    adxf->fname = fname;
    adxf->ofst = 0;
    ADXSTM_BindFile(adxf->stm, fname, dir, 0, 0xfffff);
    if (ADXSTM_GetStat(adxf->stm) == 4) {
        ADXSTM_ReleaseFile(adxf->stm);
        return -1;
    }
    adxf->fsize_byte = ADXSTM_GetFileLen(adxf->stm);
    size = adxf->fsize_byte / 2048;
    adxf->stm_ofst = 0;
    adxf->fsize_sct = size;
    adxf->stm_nsct = size;
    return 0;
}
