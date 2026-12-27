// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > adx_rnaa_6_f2.c */
/* CRI PS2RNA sound output: PS2RNA_IsOverflow.
   From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its
   CRI C, recompiled for the PS2: src/lib/adx_rnaa.c. */
#include "cri/cri_xpt.h"


extern void scePrintf(const Char8 *msg, ...);

char D_002261B8[40] = "PS2RNA_IsOverflow: not implemented\n";

/* PS2RNA_IsOverflow: the PS2 output cannot tell whether it overflowed, so it only prints that. Always 0. */
// src: RE4CRI src/lib/adx_rnaa.c ADXRNA_GetStat
Sint32 func_0013EDC8(void) {
    scePrintf(D_002261B8 /* "PS2RNA_IsOverflow: not implemented\n" */);
    return 0;
}
