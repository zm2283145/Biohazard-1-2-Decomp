// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_rnaa_3_f2.c */
/* CRI ADX sound output: the bits per sample, and a call with nothing behind it on the PS2.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c. */

typedef struct Ps2Rna Ps2Rna;

void func_0012C5A8(void);
void PS2RNA_SetBitPerSmpl(Ps2Rna *rna, int bps);

/* Calls func_0012C5A8, which is empty. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED3C
void func_00132C70(void) {
    func_0012C5A8();
}

/* Passes the bits per sample on to the PS2 output, which takes only 16. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED84
void ADXRNA_SetBitPerSmpl(Ps2Rna *rna, int bps) {
    PS2RNA_SetBitPerSmpl(rna, bps);
}
