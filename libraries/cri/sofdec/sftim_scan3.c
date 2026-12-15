// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan3.c */
/* CRI Sofdec clock: how long the time stands still. The casts to volatile stand for members that the vertical blank
   interrupt changes; SfdTim does not declare them so.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* The movie's time has changed: starts the count of how long it stands still anew. */
// src: DW4 src/cri/sftim.c sftim_ResetVtimeTmr
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim) {
    if (SFSET_GetCond(hn, 71) == 1) {
        tim->chg_base = *(volatile int *)&tim->stream_pos;
    } else {
        tim->chg_base = *(volatile int *)&tim->decoded_pos;
    }
}
