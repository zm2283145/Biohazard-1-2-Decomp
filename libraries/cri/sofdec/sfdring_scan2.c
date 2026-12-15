// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring_scan2.c */
/* CRI Sofdec time stamps (SFPTS): queuing one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item);

/* A ring buffer without a queue of time stamps. */
// src: DW4 src/cri/sfdring.c SFPTS_InitPtsQue
void SFPTS_InitPtsQue(void *ringp) {
    SfdRing *ring = ringp;
    ring->items = 0;
    ring->size = 0;
    ring->count = 0;
    ring->wr = 0;
    ring->rd = 0;
}

/* Queues a time stamp, if there is one and the buffer has a queue; a full queue is an error. */
// src: DW4 src/cri/sfdring.c SFPTS_WritePtsQue
int SFPTS_WritePtsQue(void *sfd, int index, SfdItem *item, int *full) {
    SfdPly *h = sfd;
    SfdRing *ring;

    if (item->pos < 0) {
        return 0;
    }
    ring = &h->buf[index].u.ring.ptsque;
    if (ring->items == 0) {
        return 0;
    }
    if (sfpts_WritePtsQueSub(ring, item) == -1) {
        return sfd_ReportError(h, 0xFF000421);
    }
    return 0;
}
