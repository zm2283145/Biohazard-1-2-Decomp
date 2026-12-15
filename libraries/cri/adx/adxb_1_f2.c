// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxb_1_f2.c */
/* CRI ADX decoder: ending the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c. */
#define ADXB_Finish func_00124498
#define ADXPD_Finish func_00134A78
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/skg.h"

extern AdxbObj adxb_obj[16];

/* Ends the expander and key parts and clears the 16 decoders. */
// src: DW4 src/cri/adxb.c ADXB_Finish
void ADXB_Finish(void) {
    ADXPD_Finish();
    SKG_Finish();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}
