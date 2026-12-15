// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00BB5A30_f2.c */
/* CRI ADX stream decoder: the length of a block. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

int ADXB_GetBlkLen(AdxbObj *adxb);

/* The length of one block of one channel, in bytes. */
/* likely: ADXSJD_GetBlkLen (high; passes on to ADXB_GetBlkLen, as its neighbours do) */
// src: PES6 src/overlays/https/func_00BB5A30.c func_00BB5A30
int func_0012D4B0(AdxSjdObj *sjd) {
    return ADXB_GetBlkLen(sjd->adxb);
}
