// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_ReadNw.c */
/* CRI ADXF: reading into an aligned buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"
#include "cri/adxerrs.h"

char D_0021BCA0[56] = "E0120401:'buf' isn't 64byte alignment.(ADXF_ReadNw)";

/* Starts reading nsct sectors into buf, which has to start at a multiple of 64 bytes. Returns as ADXF_ReadNw32. */
// src: DW4 src/cri/adxf.c ADXF_ReadNw
int ADXF_ReadNw(AdxfHandle *adxf, int nsct, void *buf) {
    if ((unsigned int)buf & 0x3F) {
        ADXERR_CallErrFunc1(D_0021BCA0 /* "E0120401:'buf' isn't 64byte alignment.(ADXF_ReadNw)" */);
        return -3;
    }
    return ADXF_ReadNw32(adxf, nsct, buf);
}
