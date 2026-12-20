// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > rna_crs_init.c */
/* CRI PS2RNA sound output: its critical section.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/ps2rna/obj_0015E5E0.gcc.c. */
#ifdef VERSION_F2
#define D_005359A8 rna_crs_lvl
#else
#define D_005359A8 sjcrs_svr_cnt
#endif
#define func_0015E788 RNACRS_Init

extern int D_005359A8;

/* Resets the counter used by SJCRS_BeginSvr and SJCRS_EndSvr. */
// src: DMC3 src/lib/cri/ps2rna/obj_0015E5E0.gcc.c func_0015E788
void func_0015E788(void) {
    D_005359A8 = 0;
}
