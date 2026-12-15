// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync_scan2.c */
/* CRI Sofdec joined files (SFCON): adding up the files' lengths.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Adds the length of a file to the total and keeps the last 32 totals. */
/* Returns nothing, although the header says int. */
// src: DW4 src/cri/sfdsync.c SFCON_UpdateConcatTime
int SFCON_UpdateConcatTime(void *sfd, int amount) {
    SfdPly *hn = sfd;
    char guard[16];
    SfdTim *tim = &hn->tim;
    int total;
    int count;

    sfd_Lock(guard);
    total = tim->tally.total + amount;
    count = tim->tally.count;
    count++;    /* match: on its own; as count = ... + 1 the compiler folds it into the rounding of the % below */
    tim->tally.total = total;
    tim->tally.history[count % 32] = total;
    tim->tally.count = count;
    sfd_Unlock(guard);
}
