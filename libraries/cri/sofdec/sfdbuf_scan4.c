// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_scan4.c */
/* CRI Sofdec buffers (SFBUF): the free space of a ring buffer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfbuf_RingGetSub(SfdPly *h, int index, SfdBufStat *stat, int id);

/* Gives the free pieces of a ring buffer. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetWrite
int SFBUF_RingGetWrite(void *sfd, int index, SfdBufStat *stat) {
    SfdPly *h = sfd;
    return sfbuf_RingGetSub(h, index, stat, 0);
}
