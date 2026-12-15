// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_adxsje_nsmpl_to_ofst.c */
/* CRI ADX encoder (ADXSJE): the place of a sample in the file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */

/* Where the data goes on after the first nsmpl samples, in bytes: 18-byte blocks of 32 samples for each channel,
   after the header. */
// src: DW4 src/cri/adxenc.c adxsje_nsmpl_to_ofst
int adxsje_nsmpl_to_ofst(int nch, int hdrlen, int nsmpl) {
    return (nsmpl + 31) / 32 * nch * 18 + hdrlen + 4;
}
