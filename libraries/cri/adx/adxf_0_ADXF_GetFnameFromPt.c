// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_GetFnameFromPt.c */
/* CRI ADXF: the name of an archive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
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

/* The file name of the archive whose list is loaded under the number ptid. */
// src: DW4 src/cri/adxf.c ADXF_GetFnameFromPt
char *ADXF_GetFnameFromPt(int ptid) {
    return adxf_ptinfo[ptid]->fname;
}
