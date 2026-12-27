// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_ChkPrmGfr.c */
/* CRI ADXF: checking an archive and a file number.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxerrs.h"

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

char D_0021BEB8[40] = "E9040828:'ptid' is range outside.";

char D_0021BEE0[40] = "E9040828:'flid' is range outside.";

/* Checks that archive ptid is loaded and has a file flid: 0, or -3 after an error report. */
// src: DW4 src/cri/adxf.c adxf_ChkPrmGfr
int adxf_ChkPrmGfr(unsigned int ptid, int flid) {
    AdxfPtInfo *ptinfo;

    if (ptid >= 256) {
        ADXERR_CallErrFunc1(D_0021BEB8 /* "E9040828:'ptid' is range outside." */);
        return -3;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1(D_0021BEB8 /* "E9040828:'ptid' is range outside." */);
        return -3;
    }
    if (flid < 0 || flid >= ptinfo->nfile) {
        ADXERR_CallErrFunc1(D_0021BEE0 /* "E9040828:'flid' is range outside." */);
        return -3;
    }
    return 0;
}
