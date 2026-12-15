// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014AAA0.gcc.c */
/* CRI ADX stream decoder (ADXSJD): the header bytes, and saving the decoder's state.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014AAA0.gcc.c. */
#define func_00141AA0 ADXB_TakeSnapshot
#define func_0014AC20 ADXSJD_GetSpsdInfo
#define func_0014AC28 ADXSJD_TakeSnapshot
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* The start of the sound's header, as the decoder kept it. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC20
char *func_0014AC20(AdxSjdObj *sjd) {
    return sjd->hdr;
}

/* Saves the state of the decoder's ADXB. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC28
void func_0014AC28(AdxSjdObj *sjd) {
    func_00141AA0(sjd->adxb);
}

/* Nothing to do: returns 0. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0012D7A8
int func_0012D7A8() {
    return 0;
}
