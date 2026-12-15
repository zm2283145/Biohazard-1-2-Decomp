// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00BB5A30_1_f2.c */
/* CRI ADX stream decoder: the filter setting. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

int ADXB_GetCof(AdxbObj *adxb);

/* The cutoff frequency the prediction filter is made for. */
/* likely: ADXSJD_GetCof (high; passes on to ADXB_GetCof, as its neighbours do) */
// src: PES6 src/overlays/https/func_00BB5A30.c func_00BB5A30
int func_0012D4E0(AdxSjdObj *sjd) {
    return ADXB_GetCof(sjd->adxb);
}
