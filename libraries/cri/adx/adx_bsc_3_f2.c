// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_3_f2.c */
/* CRI PS2RNA sound output: the volume.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c. */

typedef struct Ps2Rna {
    char pad0[0x30];
    int outvol;     /* 0x30 */
} Ps2Rna;

/* The volume of an output. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC
int func_0013EDA8(Ps2Rna *rna) {
    return rna->outvol;
}
