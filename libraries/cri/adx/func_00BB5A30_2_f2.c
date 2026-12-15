// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00BB5A30_2_f2.c */
/* CRI ADX stream decoder: samples put in before a loop. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

int ADXB_GetLpInsNsmpl(AdxbObj *adxb);

/* How many samples were put in at the start to make the loop fit the blocks. */
/* likely: ADXSJD_GetLpInsNsmpl (high; passes on to ADXB_GetLpInsNsmpl, as its neighbours do) */
// src: PES6 src/overlays/https/func_00BB5A30.c func_00BB5A30
int func_0012D510(AdxSjdObj *sjd) {
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}
