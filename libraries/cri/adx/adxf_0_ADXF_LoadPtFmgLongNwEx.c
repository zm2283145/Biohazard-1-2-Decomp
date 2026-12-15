// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_LoadPtFmgLongNwEx.c */
/* CRI ADXF: loading an archive list in the FMG long form.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"

int adxf_LoadPtBothNw(int ptid, int afsid, int flid, const char *fname, void *dir, AdxfPtInfo *ptinfo,
                      void *tmpbuf, int tbsize, int fmglong);

/* Starts loading an archive's file list in the FMG long form, with a scratch buffer of the caller's. */
// src: DW4 src/cri/adxf.c ADXF_LoadPtFmgLongNwEx
int ADXF_LoadPtFmgLongNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize) {
    return adxf_LoadPtBothNw(ptid, 0, 0, fname, dir, ptinfo, tmpbuf, tbsize, 1);
}
