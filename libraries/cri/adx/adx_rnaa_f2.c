// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > adx_rnaa_f2.c */
/* CRI PS2RNA sound output: PS2RNA_GetStartSmpl.
   From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its
   CRI C, recompiled for the PS2: src/lib/adx_rnaa.c. */
#include "cri/cri_xpt.h"


extern void scePrintf(const Char8 *msg, ...);

char D_00226190[40] = {
    "\120\123\062\122\116\101\137\107\145\164\123\164\141\162\164\123\155\160\154\072"
    "\040\156\157\164\040\151\155\160\154\145\155\145\156\164\145\144\012"
};

/* PS2RNA_GetStartSmpl: the PS2 output cannot tell the start sample, so it only prints that. Always 0. */
// src: RE4CRI src/lib/adx_rnaa.c ADXRNA_GetStat
Sint32 f2_func_0013ED78(void) {
    scePrintf(D_00226190 /* "PS2RNA_GetStartSmpl: not implemented\n" */);
    return 0;
}
