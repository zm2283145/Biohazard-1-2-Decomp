// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetMaxRowToYccPln.c */
/* CRI SFX: the height of a frame's planes.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets the rows of the three planes for a picture of this height, rounded down to an even number; the colour planes
   have half. */
// src: DW4 src/cri/sfx.c SFX_SetMaxRowToYccPln
void SFX_SetMaxRowToYccPln(SfxFrame *frm, int height) {
    height = height / 2 * 2;
    frm->plane[0].height = height;
    frm->plane[1].height = height >> 1;
    frm->plane[2].height = height >> 1;
}
