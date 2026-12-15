// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_1_f2.c */
/* CRI: the encoding position of the ADX encoder and the buffer of a memory stream joint.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c. */

typedef struct AdxEnc {
    char pad0[0x30];
    int encpos;     /* 0x30 */
} AdxEnc;

typedef struct SjMem {
    char pad0[0x14];
    char *buf;      /* 0x14 */
} SjMem;

/* The encoder's position, which ADXSJE_SetEncPos sets. */
/* likely: ADXSJE_GetEncPos (medium; reads what ADXSJE_SetEncPos, the next function, writes) */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC
int func_0012FA70(AdxEnc *enc) {
    return enc->encpos;
}

/* Where the joint's memory begins. */
/* likely: SJMEM_GetBufPtr (high; File 1's function of that name is the same code) */
// src: FZERO src/dol/adx/adx_bsc.c fn_80045594
char *func_0013F488(SjMem *sj) {
    return sj->buf;
}
