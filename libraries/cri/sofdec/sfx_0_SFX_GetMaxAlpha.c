// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_GetMaxAlpha.c */
/* CRI SFX: the largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* The largest alpha value, which all handles share. */
// src: DW4 src/cri/sfx.c SFX_GetMaxAlpha
int SFX_GetMaxAlpha(SfxHn *hn) {
    return CFT_GetMaxAlpha();
}
