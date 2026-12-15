// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_CloseAllHandles.c */
/* CRI ADX player: freeing every player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* Frees every player. */
// src: DW4 src/cri/adxt.c ADXT_CloseAllHandles
void ADXT_CloseAllHandles(void) {
    ADXT_DestroyAll();
}
