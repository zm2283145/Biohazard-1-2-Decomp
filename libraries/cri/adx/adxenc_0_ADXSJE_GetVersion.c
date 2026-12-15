// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_GetVersion.c */
/* CRI ADX encoder (ADXSJE): its version number.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */

/* The encoder's version, 0x100. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetVersion
int ADXSJE_GetVersion(void) {
    return 0x100;
}
