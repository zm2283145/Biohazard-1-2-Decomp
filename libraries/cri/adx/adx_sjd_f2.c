// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_sjd_f2.c */
/* CRI ADX stream decoder: the bits per sample of the data.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_sjd.c. */
#define ADXSJD_GetFmtBps func_0012D6D8
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

int ADXB_GetFmtBps(AdxbObj *adxb);

/* The bits per sample of the data the decoder reads. */
// src: FZERO src/dol/adx/adx_sjd.c fn_80041434
int ADXSJD_GetFmtBps(AdxSjdObj *sjd) {
    return ADXB_GetFmtBps(sjd->adxb);
}

/* Empty. */
// src: FZERO src/dol/adx/adx_sjd.c fn_8004216C
void func_00132CD0(void) {
}
