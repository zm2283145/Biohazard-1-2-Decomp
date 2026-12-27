// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_adxf_ChkPrmPt.c */
/* CRI ADXF: checking the arguments of a load.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxerrs.h"

char D_0021B8E8[56] = "E9040801:partition ID is range outside.(adxf_ChkPrmPt)";

char D_0021B920[48] = "E9040802:'ptinfo' is NULL.(adxf_ChkPrmPt)";

/* Checks the number and the buffer for a file list: 0, or -3 after an error report. */
// src: DW4 src/cri/adxf.c adxf_ChkPrmPt
int adxf_ChkPrmPt(unsigned int ptid, AdxfPtInfo *ptinfo) {
    if (ptid >= 256) {
        ADXERR_CallErrFunc1(D_0021B8E8 /* "E9040801:partition ID is range outside.(adxf_ChkPrmPt)" */);
        return -3;
    }
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1(D_0021B920 /* "E9040802:'ptinfo' is NULL.(adxf_ChkPrmPt)" */);
        return -3;
    }
    return 0;
}
