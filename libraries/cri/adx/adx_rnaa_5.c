// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* BOTH GAMES | libraries > cri > adx > adx_rnaa_5.c */
/* From Shadow the Hedgehog's GameCube decomp (dev-camo/shadow-decomp, used with the owner's permission, PERMISSIONS.md round 3): its CRI C, recompiled for the PS2: src/CRI/adx_rnaa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define AXRNA_SetBitPerSmpl func_0013EDC0
#ifdef VERSION_F2   /* File 2's name */
#define func_0013EDC0 PS2RNA_SetBitPerSmpl
#endif
#include "cri/adx_rna.h"

/* Forwards the PCM bit depth. */
// src: SHADOWCRI src/CRI/adx_rnaa.c ADXRNA_SetBitPerSmpl
void ADXRNA_SetBitPerSmpl(AXRNA rna, Sint32 bps)  {
    AXRNA_SetBitPerSmpl(rna, bps);
}
