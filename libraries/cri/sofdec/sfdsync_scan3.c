// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdsync_scan3.c */
/* CRI Sofdec joined files (SFCON): the lengths of the files' audio.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Queues the length in samples and the rate of a file's audio for the video; 0 when the queue is full. */
// src: DW4 src/cri/sfdsync.c SFCON_WriteTotSmplQue
int SFCON_WriteTotSmplQue(void *sfd, int nsmpl, int sfreq) {
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    char guard[16];
    int ok = 0;

    sfd_Lock(guard);
    if (tim->queue.wr - tim->queue.rd < 32) {
        tim->queue.last = sfreq;
        tim->queue.items[tim->queue.wr % 32] = nsmpl;
        ok = 1;
        tim->queue.wr++;
    }
    sfd_Unlock(guard);
    return ok;
}
