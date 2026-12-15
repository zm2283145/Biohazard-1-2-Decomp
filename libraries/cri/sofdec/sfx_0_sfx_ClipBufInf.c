// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_ClipBufInf.c */
/* CRI SFX: cutting a plane.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Makes a plane start x pixels to the right and y rows down. */
// src: DW4 src/cri/sfx.c sfx_ClipBufInf
void sfx_ClipBufInf(SfxPlane *plane, int y, int x) {
    plane->height = plane->height - y;
    plane->addr = plane->addr + y * plane->pitch + x;
}
