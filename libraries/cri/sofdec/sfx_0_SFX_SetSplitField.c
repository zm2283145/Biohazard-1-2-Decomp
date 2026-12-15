// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetSplitField.c */
/* CRI SFX: the output mode, interlaced or progressive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets whether the handle's output is progressive. The member has the name of DW4's, whose SFX_SetSplitField sets the
   same place. */
// src: DW4 src/cri/sfx.c SFX_SetSplitField
void SFX_SetProgOut(SfxHn *hn, int value) {
    hn->splitField = value;
}
