// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00157780.gcc_1.c */
/* CRI Sofdec (SFMPS): freeing the demultiplexer's handle.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c. */
#define func_00157948 MPS_Destroy
#define func_00157A18 sfmps_DestroySub
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Frees the MPS handle. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18
int func_00157A18(MpsHn *mps) {
    return func_00157948(mps);
}
