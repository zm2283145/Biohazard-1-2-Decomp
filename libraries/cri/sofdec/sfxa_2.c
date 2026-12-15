// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa_2.c */
/* CRI SFX, depth part (SFXZ): its set-up. DW4's SFXA_Init has the same shape.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxzmv_InitLibWork(void);

/* Sets up the depth part of the library. */
// src: DW4 src/cri/sfxa.c SFXA_Init
void SFXZ_Init(void) {
    sfxzmv_InitLibWork();
}
