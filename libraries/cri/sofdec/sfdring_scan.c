// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring_scan.c */
/* CRI Sofdec time stamps (SFPTS): finding the one that belongs to a position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span);
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span);

/* The time stamp that belongs to a position in a ring buffer; a negative one in *out means none. */
// src: DW4 src/cri/sfdring.c SFPTS_ReadPtsQue
int SFPTS_ReadPtsQue(SfdPly *h, int index, unsigned int pos, SfdItem *out) {
    SfdBufEnt *ents = h->buf;       /* match: with &h->buf[index] the offset of buf goes into each load */
    SfdBufRing *buf;
    SfdRing *ring;
    unsigned int span;
    unsigned int base;

    out->pos = -1;
    buf = &ents[index].u.ring;
    ring = &buf->ptsque;
    span = buf->sup.size;
    base = (unsigned int)buf->sup.buf;
    if (ring->items == 0) {
        return 0;
    }
    sfpts_ReadPtsQueSub(ring, pos < base + span ? pos : pos - span, out, base, span);
    return 0;
}

/* Drops the time stamps before the one that belongs to a position and reads that one, which stays. */
// src: DW4 src/cri/sfdring.c sfpts_ReadPtsQueSub
void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span) {
    int skip;
    int rd;
    if (ring->count == 0) {
        return;
    }
    skip = sfpts_SearchPtsQue(ring, pos, base, span);
    if (skip == -1) {
        return;
    }
    rd = ring->rd + skip;
    if (rd >= ring->size) {
        rd -= ring->size;
    }
    ring->rd = rd;
    ring->count -= skip;
    *out = ring->items[rd];
}

/* How many time stamps stand before the one whose data holds a position; the data can go round the end of the ring. -1
   when there is none. */
// src: DW4 src/cri/sfdring.c sfpts_SearchPtsQue
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span) {
    int size = ring->size;
    unsigned int end = base + span;
    int rd = ring->rd;
    int n;
    SfdItem *item;
    unsigned int start;
    unsigned int stop;
    for (n = 0; n < ring->count; n++) {
        item = &ring->items[rd];
        start = (unsigned int)item->addr;
        stop = start + item->size;
        if (stop <= end) {
            if (pos >= start && pos < stop) {
                return n;
            }
        } else if ((pos >= start && pos < end) || (pos >= base && pos < stop - span)) {
            return n;
        }
        rd = (rd + 1 < size) ? rd + 1 : rd + 1 - size;
    }
    return -1;
}
