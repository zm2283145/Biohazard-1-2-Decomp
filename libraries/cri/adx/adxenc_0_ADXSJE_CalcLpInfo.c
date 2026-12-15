// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_CalcLpInfo.c */
/* CRI ADX encoder (ADXSJE): placing a loop.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#include "cri/adxdcd.h"

int adxsje_nsmpl_to_ofst(int nch, int hdrlen, int nsmpl);

/* For a loop from sample spos to epos: how many samples to insert before the sound so that the loop starts on a whole
   block, the header length that puts the start of the loop on a 2048-byte sector, and where the loop starts and ends
   in the file. */
// src: DW4 src/cri/adxenc.c ADXSJE_CalcLpInfo
void ADXSJE_CalcLpInfo(int nch, int spos, int epos, int *hdrlen, int *ins_nsmpl, int *sofst, int *eofst) {
    int blk;
    int nblk;
    int body;
    int hdr;
    int tail;

    blk = nch == 1 ? 64 : 32;
    *ins_nsmpl = (blk - spos % blk) % blk;
    nblk = (spos + *ins_nsmpl) / 32 * nch;
    body = nblk * 18;
    hdr = ADX_CalcHdrInfoLen(1, 0, 4, 4);
    tail = (2048 - (body + hdr + 4) % 2048) % 2048;
    *hdrlen = hdr + tail;
    *sofst = adxsje_nsmpl_to_ofst(nch, *hdrlen, spos + *ins_nsmpl);
    *eofst = adxsje_nsmpl_to_ofst(nch, *hdrlen, epos + *ins_nsmpl);
}
