// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_DetachPl2.c */
/* CRI ADX player: the Pro Logic II part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"

AdxtHookFunc adxt_detach_pl2 = 0;

/* Takes the Pro Logic II encoder off a player, when that part is installed. */
// src: DW4 src/cri/adxt.c ADXT_DetachPl2
void ADXT_DetachPl2(AdxtObj *adxt) {
    if (adxt_detach_pl2 != 0) {
        adxt_detach_pl2(adxt);
    }
}
