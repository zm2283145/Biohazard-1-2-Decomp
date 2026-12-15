// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxz_scan4.c */
/* CRI SFX, depth part (SFXZ): a handle's start values.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c. */
#include "cri/sfx.h"

/* Clears a handle's depth range: SFXZ_IsSetZclip then says that none is set. */
// src: DW4 src/cri/sfxz.c sfxzmv_InitHn
void sfxzmv_InitHn(SfxZHn *zhn) {
    zhn->zmin = 0.0f;
    zhn->zmax = 0.0f;
}
