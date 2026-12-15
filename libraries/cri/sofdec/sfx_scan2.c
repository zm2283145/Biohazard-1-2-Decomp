// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_scan2.c */
/* CRI SFX: the largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void SFXSET_SetTblPtn(SfxHn *hn, int value);

/* Sets the largest alpha value, for all handles, and has this handle's conversion table made anew. */
// src: DW4 src/cri/sfx.c SFX_SetMaxAlpha
void SFX_SetMaxAlpha(SfxHn *hn, int value) {
    CFT_SetMaxAlpha(value);
    SFXSET_SetTblPtn(hn, 0);
}
