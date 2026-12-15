// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync_scan.c */
/* CRI Sofdec joined files (SFCON): the time in the file now playing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

/* The time since the start of the file now playing, and which of the joined files that is. An invalid handle is an
   error. */
// src: DW4 src/cri/sfdsync.c SFD_GetTimePerFile
int SFD_GetTimePerFile(SfdPly *hn, int *time, int *unit, int *pos) {
    char guard[16];
    int rate;
    int ret;
    int elapsed;
    int i;
    int n;
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000162);
    }
    rate = hn->tim.vofst.unit;
    tim = &hn->tim;
    *pos = 0;
    ret = SFTIM_GetTimeSub(hn, time, unit);
    elapsed = 0;
    if (tim->tally.total == 0) {
        return ret;
    }
    if (*unit == 1) {
        return ret;
    }
    sfd_Lock(guard);
    n = tim->tally.count;
    for (i = 0; i < 32; i++) {
        elapsed = UTY_MulDiv(tim->tally.history[n % 32], *unit, rate);
        if (*time >= elapsed) {
            break;
        }
        n--;
    }
    *pos = n;
    *time = *time - elapsed;
    if (*time < 0) {
        *time = 0;
    }
    sfd_Unlock(guard);
    return ret;
}
