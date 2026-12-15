// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_CALC_BYTE2SCT.c */
/* CRI ADXF: bytes to sectors.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */

/* How many 2048-byte sectors that many bytes take. */
// src: DW4 src/cri/adxf.c ADXF_CALC_BYTE2SCT
int ADXF_CALC_BYTE2SCT(int bytes) {
    return bytes / 2048 + (bytes % 2048 > 0);
}
