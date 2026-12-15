// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetOptimizeSpeed.c */
/* CRI SFX: setting up the reader of picture user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sud.h"

/* Sets up the part that reads the pictures' user data (SUD). DW4's SFX_SetOptimizeSpeed has the same shape. */
// src: DW4 src/cri/sfx.c SFX_SetOptimizeSpeed
void SFXSUD_Init(void) {
    SUD_Init();
}
