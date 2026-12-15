// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan5.c */
/* CRI Sofdec clock: moving the clocks on by hand. The casts to volatile stand for members that the vertical blank
   interrupt changes; SfdTim does not declare them so.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

/* Moves the vertical blank clocks on by a time. */
// src: DW4 src/cri/sftim.c sftim_AddHnVbIn
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate) {
    SfdTim *tim = &hn->tim;
    int delta;
    delta = UTY_MulDiv(sfd_lib.tim.vrate, pos, rate);
    *(volatile int *)&tim->stream_pos += delta;
    *(volatile int *)&tim->count += delta;
}

/* Moves the application's clock on by a time. */
// src: DW4 src/cri/sftim.c sftim_AddExtClock
void sftim_AddExtClock(SfdPly *hn, int pos, int rate) {
    SfdTim *tim = &hn->tim;
    int delta;
    delta = UTY_MulDiv(tim->rate, pos, rate);
    tim->decoded_pos += delta;
}
