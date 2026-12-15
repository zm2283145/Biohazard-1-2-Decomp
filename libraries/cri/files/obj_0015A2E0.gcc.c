// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > obj_0015A2E0.gcc.c */
/* CRI's host device (HTCI): its debug level.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015A2E0.gcc.c. */
#define D_0052C274 htg_ci_dbg_out_lv
#define func_0015A368 htCiSetOutputDebugLevel

extern int D_0052C274;

/* Sets how much debug text the host device prints. */
// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A368
void func_0015A368(int level) {
    D_0052C274 = level;
}

/* How much debug text the host device prints. */
int htCiGetOutputDebugLevel(void) {
    return D_0052C274;
}
