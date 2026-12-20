// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_1_f2.c */
/* CRI: the encoding position of the ADX encoder.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c. */

typedef struct AdxEnc {
    char pad0[0x30];
    int encpos;     /* 0x30 */
} AdxEnc;

/* The encoder's position, which ADXSJE_SetEncPos sets. */
/* likely: ADXSJE_GetEncPos (medium; reads what ADXSJE_SetEncPos, the next function, writes) */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC
int func_0012FA70(AdxEnc *enc) {
    return enc->encpos;
}
