// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_GetInfo.c */
/* CRI ADX encoder (ADXSJE): reading an ADX header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#include "cri/adxdcd.h"

/* Reads the bits per sample, the channels, the sample rate and the sample count from an ADX header. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetInfo
int ADXSJE_GetInfo(unsigned char *data, int size, int *bps, int *nch, int *sfreq, int *nsmpl) {
    short hdrlen;
    signed char type;
    signed char hdr_bps;
    signed char blklen;
    signed char hdr_nch;
    int blksmpl;
    int result;

    result = ADX_DecodeInfo(data, size, &hdrlen, &type, &hdr_bps, &blklen, &hdr_nch, sfreq, nsmpl, &blksmpl);
    *nch = hdr_nch;
    *bps = hdr_bps;
    return result;
}
