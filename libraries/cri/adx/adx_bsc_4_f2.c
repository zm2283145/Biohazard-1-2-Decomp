// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_4_f2.c */
/* CRI ADX encoder: the encoding position.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c. */

typedef struct AdxEnc {
    char pad0[0x30];
    int encpos;     /* 0x30 */
} AdxEnc;

/* The encoder's position, which ADXSJE_SetEncPos sets: the same code as func_0012FA70. */
/* likely: ADXSJE_GetEncPos (medium; stands right after ADXSJE_SetEncPos) */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC
int func_0012FA80(AdxEnc *enc) {
    return enc->encpos;
}
