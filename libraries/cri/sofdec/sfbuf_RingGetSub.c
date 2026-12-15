// cc: ee-gcc2.96 -O2 -g3
/* BOTH GAMES | libraries > cri > sofdec > sfbuf_RingGetSub.c */
/* CRI Sofdec buffers (SFBUF): the pieces of a ring buffer.
   From a decomp.me scratch (decomp.me/scratch/X13jD), changed to Outbreak's version. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/sj.h"

typedef struct {
    unsigned int pad;
} SfdCs;

int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second);
void SFLIB_LockCs(SfdCs *cs);
void SFLIB_UnlockCs(SfdCs *cs);

/* Where the free space (id 0) or the data (id 1) of ring buffer index stands, as up to two pieces; nothing is taken
   from the ring. All zero when the buffer is not in use or has no stream joint. Always returns 0. */
// src: DECOMPME X13jD.c sfbuf_RingGetSub
int sfbuf_RingGetSub(SfdPly *sfd, int index, SfdBufStat *stat, int id) {
    SfdCs cs;
    SfdSjChunk first;
    SfdSjChunk second;
    int used;
    SfdSj *sj;
    SfdBufEnt *buf;
    SfdBufRing *ring;
    SfdBufEnt *bufs = sfd->buf;     /* match: with &sfd->buf[index] the offset of buf goes into each load */

    buf = &bufs[index];
    ring = &buf->u.ring;            /* match: read through the union, sj is loaded before the stores below */
    sj = ring->sup.sj;

    stat->ck0.data = 0;
    stat->ck0.len = 0;
    stat->ck1.data = 0;
    stat->ck1.len = 0;
    stat->tailLen = 0;
    stat->tailFlag = 0;
    used = buf->used;
    stat->tailData = 0;

    if (used && sj) {
        SFLIB_LockCs(&cs);
        sfbuf_PeekChunk(sj, id, &first, &second);
        stat->ck0.data = first.data;
        stat->ck0.len = first.len;
        stat->ck1.data = second.data;
        stat->ck1.len = second.len;
        SFLIB_UnlockCs(&cs);
        return 0;       /* match: with only the last return, the code after this call is in another order */
    }
    return 0;
}
