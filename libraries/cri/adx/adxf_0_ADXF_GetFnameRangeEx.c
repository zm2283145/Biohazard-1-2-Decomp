// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetFnameRangeEx.c */
/* CRI ADXF: the place of a file in an archive, with the folder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/string_2.h"
#include "cri/cri_adxf.h"

struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;

    signed char rev;
    char fname[256];
    void *curdir;
    int base;
    unsigned int top;
};

extern AdxfPtInfo *adxf_ptinfo[256];

int adxf_ChkPrmGfr(unsigned int ptid, int flid);

/* As ADXF_GetFnameRange, with the archive's folder. The list holds each file's length in sectors, in 32 bits in the
   FMG long form (rev 1) and in 16 bits otherwise, so the start is the sum of the lengths before it. */
// src: DW4 src/cri/adxf.c ADXF_GetFnameRangeEx
int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *nsct) {
    AdxfPtInfo *ptinfo;
    int ret;
    int off;
    int i;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *dir = 0;
        *ofst = -1;
        *nsct = -1;
        return ret;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo->rev == 1) {
        unsigned int *tbl = &ptinfo->top;

        off = *tbl++;
        for (i = 0; i < flid; i++) {
            off += tbl[i];
        }
        *nsct = tbl[flid];
    } else {
        unsigned short *tbl = (unsigned short *)&ptinfo->top;

        off = *tbl++;
        for (i = 0; i < flid; i++) {
            off += tbl[i];
        }
        *nsct = tbl[flid];
    }
    strncpy(fname, ptinfo->fname, 256);
    *dir = ptinfo->curdir;
    *ofst = ptinfo->base + off;
    return ret;
}
