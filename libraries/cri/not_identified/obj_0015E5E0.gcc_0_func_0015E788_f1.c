// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0015E5E0.gcc_0_func_0015E788_f1.c */
/* CRI PS2RNA sound output: its critical section.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/ps2rna/obj_0015E5E0.gcc.c. */
#define D_005359A8 sjcrs_svr_cnt
#define func_0015E788 RNACRS_Init

extern int D_005359A8;

/* Clears the count of nested locks. */
// src: DMC3 src/lib/cri/ps2rna/obj_0015E5E0.gcc.c func_0015E788
void func_0015E788(void) {
    D_005359A8 = 0;
}
