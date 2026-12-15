// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfxset_ShiftBufInfByLine.c */
/* CRI SFX: moving a plane down.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Leaves out the first lines of a plane. */
// src: DW4 src/cri/sfx.c sfxset_ShiftBufInfByLine
void sfxset_ShiftBufInfByLine(SfxPlane *plane, int lines) {
    int pitch = plane->pitch;
    int addr = plane->addr;
    plane->height -= lines;
    plane->addr = addr + lines * pitch;
}
