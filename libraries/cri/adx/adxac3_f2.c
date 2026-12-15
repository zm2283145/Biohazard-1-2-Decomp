// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxac3_f2.c */
/* CRI ADX decoder: the input of AC-3 data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxac3.c. */
#define ADXB_SetAc3InSj func_00122B00
#define adxb_ac3_setinsjfn D_001F1D18
#include "cri/adxb_ob.h" /* Outbreak's layout */

extern void (*adxb_ac3_setinsjfn)(void *ac3, SfdSj *sj);

/* Gives the input stream joint sj to the AC-3 part of the decoder, when it has one. */
// src: DW4 src/cri/adxac3.c ADXB_Ac3TermSupply
void ADXB_SetAc3InSj(AdxbObj *adxb, SfdSj *sj) {
    if (adxb->ac3 != 0) {
        adxb_ac3_setinsjfn(adxb->ac3, sj);
    }
}
