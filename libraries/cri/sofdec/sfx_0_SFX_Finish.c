// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_Finish.c */
/* CRI SFX: closing the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

extern int sfx_init_cnt;
void SFXSUD_Finish(void);

/* Closes the library, if it was set up. */
// src: DW4 src/cri/sfx.c SFX_Finish
void SFX_Finish(void) {
    if (sfx_init_cnt > 0) {
        SFXZ_Finish();
        SFXA_Finish();
        SFXSUD_Finish();
        CFT_Finish();
        sfx_init_cnt--;
    }
}
