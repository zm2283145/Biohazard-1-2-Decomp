// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsHeader.c */
/* CRI ADX player: recognising an ADX header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxdcd.h"

/* Whether the data starts with an ADX header (0x8000); *hdrlen is then its length. */
// src: DW4 src/cri/adxt.c ADXT_IsHeader
int ADXT_IsHeader(unsigned char *buf, int len, int *hdrlen) {
    short ofst;
    signed char type;
    signed char bps;
    signed char blklen;
    signed char nch;
    int nsmpl;
    int blksmpl;
    int sfreq;
    unsigned short word;

    if (len < 2) {
        return 0;
    }
    word = *(unsigned short *)buf;
    if ((unsigned short)((word >> 8) | (word << 8)) != 0x8000) {
        return 0;
    }
    if (ADX_DecodeInfo(buf, len, &ofst, &type, &bps, &blklen, &nch, &sfreq, &nsmpl, &blksmpl) < 0) {
        return 0;
    }
    *hdrlen = ofst;
    return 1;
}
