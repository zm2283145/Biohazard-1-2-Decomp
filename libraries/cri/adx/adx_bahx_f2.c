// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* FILE 2 ONLY | libraries > cri > adx > adx_bahx_f2.c */
/* From Shadow the Hedgehog's GameCube decomp (dev-camo/shadow-decomp, used with the owner's permission, PERMISSIONS.md round 3): its CRI C, recompiled for the PS2: src/CRI/adx_bahx.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here. */

#include "cri/adx_b.h"

extern void (*ahxexecfunc)(ADXB adxb);

/* One decode step of an AHX stream (through the registered hook). */
// src: SHADOWCRI src/CRI/adx_bahx.c ADXB_ExecOneAhx
void ADXB_ExecOneAhx(ADXB adxb)  {
    ahxexecfunc(adxb);
}
