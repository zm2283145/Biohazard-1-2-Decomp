// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014FAE0.gcc_o1.c */
/* CRI ADX stream decoder (ADXSJD): its samples per block.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0014FAE0.gcc_o1.c. */
#define func_0014AAE8 ADXB_GetBlkSmpl
#define func_0014FC30 ADXSJD_GetBlkSmpl
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* The samples per block of the decoder's ADXB. */
// src: DMC3 src/lib/cri/adx/obj_0014FAE0.gcc_o1.c func_0014FC30
int func_0014FC30(AdxSjdObj *sjd) {
    return func_0014AAE8(sjd->adxb);
}
