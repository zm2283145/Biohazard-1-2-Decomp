// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_GetCompoMode.c */
/* CRI SFX: the composition mode.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* The handle's composition mode: how a frame's alpha is made. */
// src: DW4 src/cri/sfx.c SFX_GetCompoMode
int SFX_GetCompoMode(SfxHn *hn) {
    return hn->compo;
}
