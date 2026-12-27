// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adx_bahx_2.c */
/* From Shadow the Hedgehog's GameCube decomp (dev-camo/shadow-decomp, used with the owner's permission, PERMISSIONS.md round 3): its CRI C, recompiled for the PS2: src/CRI/adx_bahx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define ahxexecfunc D_001EDCB4
#ifdef VERSION_F2   /* File 2's names for these */
#define D_001EDCB4 ahxexecfunc
#endif
#include "cri/adx_b.h"

extern void (*ahxexecfunc)(ADXB adxb);

#ifdef VERSION_F2
void (*ahxexecfunc)(ADXB adxb) = 0;
#endif

/* One decode step of an AHX stream (through the registered hook). */
// src: SHADOWCRI src/CRI/adx_bahx.c ADXB_ExecOneAhx
void ADXB_ExecOneAhx(ADXB adxb)  {
    ahxexecfunc(adxb);
}
