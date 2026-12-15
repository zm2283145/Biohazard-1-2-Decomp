// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_GetSplitField.c */
/* CRI SFX: the output mode, interlaced or progressive.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Whether the handle's output is progressive. The member has the name of DW4's, whose SFX_GetSplitField reads the
   same place. */
// src: DW4 src/cri/sfx.c SFX_GetSplitField
int SFX_GetProgOut(SfxHn *hn) {
    return hn->splitField;
}
