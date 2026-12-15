// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > libkernl_1_f2.c */
/* main: Sony and C runtime library code (libkernl). */
#define D_00486190 rna_crs_lvl
#define sceResetttyinit func_0013EEC8

extern int D_00486190;

/* SJCRS_Finish in Outbreak, of the CRI library: clears the lock depth of its critical section. */
// src: SYPHON src/lib/libkernl/libkernl.c sceResetttyinit
void sceResetttyinit(void) {
    D_00486190 = 0;
}
