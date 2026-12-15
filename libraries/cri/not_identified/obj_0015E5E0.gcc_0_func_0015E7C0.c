// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0015E5E0.gcc_0_func_0015E7C0.c */
/* CRI SFA: ending the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/ps2rna/obj_0015E5E0.gcc.c. */
#define D_005359A8 sfa_init_cnt
#define func_0015E7C0 SFA_Finish

extern int D_005359A8;         /* how often SFA was started */

/* Counts one user of SFA less and returns the count. */
// src: DMC3 src/lib/cri/ps2rna/obj_0015E5E0.gcc.c func_0015E7C0
int func_0015E7C0() {
    return --D_005359A8;
}
