// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan6.c */
/* CRI Sofdec clock: the kept time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

/* The time kept at the last server call, or the clock's when none is kept yet. */
// src: DW4 src/cri/sftim.c SFTIM_GetTime
int SFTIM_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    if (tim->cached_pos == -5) {
        return SFTIM_GetNowTime(hn, time, unit);
    }
    *time = tim->cached_pos;
    *unit = tim->cached_rate;
    return 0;
}
