// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* FILE 2 ONLY | libraries > cri > adx > adx_rnaa_f2.c */
/* CRI PS2RNA sound output: PS2RNA_GetStartSmpl.
   From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its
   CRI C, recompiled for the PS2: src/lib/adx_rnaa.c. */
#include "cri/cri_xpt.h"

extern char D_00226190[];

extern void scePrintf(const Char8 *msg, ...);

/* PS2RNA_GetStartSmpl: the PS2 output cannot tell the start sample, so it only prints that. Always 0. */
// src: RE4CRI src/lib/adx_rnaa.c ADXRNA_GetStat
Sint32 f2_func_0013ED78(void) {
    scePrintf(D_00226190 /* "PS2RNA_GetStartSmpl: not implemented\n" */);
    return 0;
}
