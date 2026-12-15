// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > sj_mem_3_f2.c */
/* CRI PS2RNA sound output: PS2RNA_SetTotalNumSmpl.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c. */

extern char D_00226230[];

int scePrintf(const char *format, ...);

/* PS2RNA_SetTotalNumSmpl: the PS2 output has no such call, so it only prints that. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057D60
void func_0013EE40(void) {
    scePrintf(D_00226230 /* "PS2RNA_SetTotalNumSmpl: not implemented\n" */);
}
