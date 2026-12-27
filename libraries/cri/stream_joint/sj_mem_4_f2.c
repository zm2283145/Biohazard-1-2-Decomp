// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > stream joint > sj_mem_4_f2.c */
/* CRI PS2RNA sound output: PS2RNA_SetPcmType.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c. */


int scePrintf(const char *format, ...);

char D_002260F0[40] = {
    "\120\123\062\122\116\101\137\123\145\164\120\143\155\124\171\160\145\072\040\156"
    "\157\164\040\151\155\160\154\145\155\145\156\164\145\144\012"
};

/* PS2RNA_SetPcmType: the PS2 output has no such call, so it only prints that. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057D60
void func_0013E940(void) {
    scePrintf(D_002260F0 /* "PS2RNA_SetPcmType: not implemented\n" */);
}
