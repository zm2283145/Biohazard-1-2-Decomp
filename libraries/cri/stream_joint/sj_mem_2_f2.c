// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > sj_mem_2_f2.c */
/* CRI PS2RNA sound output: PS2RNA_ClearOverflow.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c. */

extern char f2_D_002261E0[];

int scePrintf(const char *format, ...);

/* PS2RNA_ClearOverflow: the PS2 output has no such call, so it only prints that. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057D60
void func_0013EDF0(void) {
    scePrintf(f2_D_002261E0 /* "PS2RNA_ClearOverflow: not implemented\n" */);
}
