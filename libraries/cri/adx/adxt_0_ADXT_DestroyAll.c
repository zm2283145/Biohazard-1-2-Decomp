// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_DestroyAll.c */
/* CRI ADX player: freeing every player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

/* Frees every player. */
// src: DW4 src/cri/adxt.c ADXT_DestroyAll
void ADXT_DestroyAll(void) {
    AdxtObj *adxt = adxt_obj;
    int i;

    for (i = ADXT_MAX_OBJ - 1; i >= 0; i--, adxt++) {
        if (adxt->used == 1) {
            ADXT_Destroy(adxt);
        }
    }
}
