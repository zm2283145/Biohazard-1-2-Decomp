// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_scan3.c */
/* CRI Sofdec buffers (SFBUF): moving a ring buffer's positions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfbuf_ResetConti(SfdBufRing *body);
int sfbuf_MoveChunk(SfdSj *sj, int id, int len);
void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);

/* Moves the write (id 0) or read (id 1) position of a ring buffer len bytes on and counts them. Fewer than len bytes in
   two pieces is an error; an unused buffer is not. */
// src: DW4 src/cri/sfdbuf.c sfbuf_RingAddSub
int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    SfdSj *sj = body->sup.sj;
    int ret = 0;
    int moved;
    int rest;
    int cs;
    if (len == 0) {
        return 0;
    }
    if (ent->used == 0 || sj == 0) {
        return 0;
    }
    SFLIB_LockCs(&cs);
    moved = sfbuf_MoveChunk(sj, id, len);
    if (moved < len) {
        rest = len - moved;
        if (sfbuf_MoveChunk(sj, id, rest) < rest) {
            ret = sfd_ReportError(h, 0xFF00040B);
        }
    }
    if (id == 1) {
        if (index == id) {
            sfbuf_ResetConti(body);
        }
        if (body->rtot >= 0) {
            body->rtot += len;
        }
    } else {
        if (body->wtot >= 0) {
            body->wtot += len;
        }
    }
    h->pending = 1;
    SFLIB_UnlockCs(&cs);
    return ret;
}
