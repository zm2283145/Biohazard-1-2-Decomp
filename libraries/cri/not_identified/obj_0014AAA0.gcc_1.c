// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014AAA0.gcc_1.c */
/* CRI ADX stream decoder (ADXSJD): going back to a saved state.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014AAA0.gcc.c. */
#define func_00141AA0 ADXB_RestoreSnapshot
#define func_0014AC28 ADXSJD_RestoreSnapshot
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Brings back the saved state of the decoder's ADXB. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC28
void func_0014AC28(AdxSjdObj *sjd) {
    func_00141AA0(sjd->adxb);
}
