// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxac3_scan.c */
/* CRI ADX decoder: telling an AC-3 stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxac3.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

/* 1 when the AC-3 sync word 0x0B77 stands at the start or 16 bytes in. */
// src: DW4 src/cri/adxac3.c ADXB_CheckAc3
int ADXB_CheckAc3(unsigned char *hdr) {
    if (hdr[0] == 0x0b && hdr[1] == 0x77) {
        return 1;
    }
    if (hdr[16] == 0x0b && hdr[17] == 0x77) {
        return 1;
    }
    return 0;
}
