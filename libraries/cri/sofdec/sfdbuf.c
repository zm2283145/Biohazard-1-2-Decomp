// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf.c */
/* CRI Sofdec buffers (SFBUF): setting the buffers up, ring buffer positions and stream joints.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/string_2.h"
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfbuf_DestroySjSub(SfdPly *h, int index);
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag);
void sfbuf_InitUoSj(SfdUoch *uoch);
int sfbuf_ChkSupSj(SfdBufInf *inf);
int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index);
void sfbuf_InitConti(SfdBufDlm *cur);
int sfbuf_RingAddSub(SfdPly *h, int index, int len, int id);
int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second);

/* Cuts the buffer memory into the eight buffers by their sizes. */
// src: DW4 src/cri/sfdbuf.c sfbuf_MakeBufPtr
void sfbuf_MakeBufPtr(char **areas, int *sizes, char *base) {
    int i;
    for (i = 0; i < 8; i++) {
        areas[i] = base;
        base += sizes[i];
    }
}

/* Frees the stream joints of the three input buffers. */
// src: DW4 src/cri/sfdbuf.c SFBUF_DestroySj
void SFBUF_DestroySj(void *sfd) {
    SfdPly *h = sfd;
    sfbuf_DestroySjSub(h, 0);
    sfbuf_DestroySjSub(h, 1);
    sfbuf_DestroySjSub(h, 2);
}

/* Clears an audio ring; its area is there, its sample format comes later (SFBUF_FixAringBuf). */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitAringBuf
void sfbuf_InitAringBuf(SfdBufEnt *ents, char **areas, int *sizes, int index) {
    char **area = &areas[index];
    int *size = &sizes[index];
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body = &ent->u.aring;
    sfbuf_InitBufData(ent, 2, *size != 0);
    body->sup.data = *area;
    body->sup.sj = (SfdSj *)*size;
    body->sup.buf = 0;
    body->sup.size = 0;
    body->sup.xsize = 0;
    body->sup.p0 = 0;
    body->ch1.pos = 0;
    body->ch1.len = 0;
    body->wpos = 0;
    body->rpos = 0;
    body->wtot = 0;
    body->rtot = 0;
}

/* Clears the buffer entry of the user outputs. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitUoSjBuf
void sfbuf_InitUoSjBuf(SfdBufEnt *ents, char **areas, int *sizes, int index) {
    SfdBufEnt *ent = &ents[index];
    SfdUoch *uoch = ent->u.uoch;

    sfbuf_InitBufData(ent, 3, 1);
    sfbuf_InitUoSj(uoch);
}

/* Sets a buffer's kind and whether it is in use, with no element connected to it. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitBufData
void sfbuf_InitBufData(SfdBufEnt *ent, int state, int flag) {
    ent->mode = state;
    ent->used = flag;
    ent->prepFlg = 0;
    ent->termFlg = 0;
    ent->inTr = 9;
    ent->outTr = 9;
}

/* Clears the three user outputs. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitUoSj
void sfbuf_InitUoSj(SfdUoch *uoch) {
    int i;

    for (i = 0; i < 3; i++) {
        uoch[i].sj = 0;
        uoch[i].begin = 0;
        uoch[i].end = 0;
        uoch[i].arg = 0;
    }
}

/* Connects the caller's stream joint as the movie's input: to the system, the video or the audio part, whichever the
   movie has first. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetSupplySj
int SFBUF_SetSupplySj(void *sfd, SfdBufInf *inf) {
    SfdPly *h = sfd;
    int index;
    if (sfbuf_ChkSupSj(inf) != 0) {
        return sfd_ReportError(h, 0xFF000408);
    }
    if (SFTRN_IsSetup(h, 1) != 0) {
        index = 0;
    } else if (SFTRN_IsSetup(h, 2) != 0) {
        index = 1;
    } else if (SFTRN_IsSetup(h, 3) != 0) {
        index = 2;
    } else {
        index = 0;
    }
    return sfbuf_SetSupplySjSub(h, inf, index);
}

/* -1 when a supply has no stream joint, or neither an area nor a ring buffer with a size. */
// src: DW4 src/cri/sfdbuf.c sfbuf_ChkSupSj
int sfbuf_ChkSupSj(SfdBufInf *inf) {
    if (inf->sj == 0) {
        return -1;
    }
    if (inf->data == 0) {
        if (inf->buf == 0) {
            return -1;
        }
        if (inf->size <= 0) {
            return -1;
        }
        if ((int)inf->p0 > 0) {
            return -1;
        }
    }
    return 0;
}

/* Puts a supply into a ring buffer and clears its counts, its delimiter and its queue of time stamps. */
// src: DW4 src/cri/sfdbuf.c sfbuf_SetSupSj
void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag) {
    int lock;
    sfd_Lock(&lock);
    ent->used = flag;
    memcpy(&body->sup, src, sizeof(SfdBufInf));
    sfbuf_InitConti(&body->dlm);
    body->wtot = 0;
    body->rtot = 0;
    SFPTS_InitPtsQue(&body->ptsque);
    sfd_Unlock(&lock);
}

/* Forgets the delimiter found. */
// src: DW4 src/cri/sfdbuf.c sfbuf_InitConti
void sfbuf_InitConti(SfdBufDlm *cur) {
    cur->pos = 0;
    cur->end = 0;
}

/* Moves the write position of a ring buffer len bytes on. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingAddWrite
int SFBUF_RingAddWrite(void *sfd, int index, int len, int tail) {
    SfdPly *h = sfd;
    return sfbuf_RingAddSub(h, index, len, 0);
}

/* Moves the read position of a ring buffer len bytes on. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingAddRead
int SFBUF_RingAddRead(void *sfd, int index, int len) {
    SfdPly *h = sfd;
    return sfbuf_RingAddSub(h, index, len, 1);
}

/* Forgets the delimiter found when the reader has passed it. */
// src: DW4 src/cri/sfdbuf.c sfbuf_ResetConti
void sfbuf_ResetConti(SfdBufRing *body) {
    SfdBufDlm *cur = &body->dlm;
    SfdSjChunk first;
    SfdSjChunk second;
    char *pos;
    sfbuf_PeekChunk(body->sup.sj, 1, &first, &second);
    pos = cur->pos;
    if (pos < first.data || pos >= first.data + first.len) {
        if (pos < second.data || pos >= second.data + second.len) {
            cur->pos = 0;
            cur->end = 0;
        }
    }
}

/* The one or two pieces of a stream joint's line, which stay in it; returns how many bytes the line holds. */
// src: DW4 src/cri/sfdbuf.c sfbuf_PeekChunk
int sfbuf_PeekChunk(SfdSj *sj, int id, SfdSjChunk *first, SfdSjChunk *second) {
    int available = sj->vtbl->getNumData(sj, id);
    sj->vtbl->getChunk(sj, id, 0x7FFFFFFF, first);
    if (first->len < available) {
        sj->vtbl->getChunk(sj, id, 0x7FFFFFFF, second);
        sj->vtbl->ungetChunk(sj, id, second);
    } else {
        second->data = 0;
        second->len = 0;
    }
    sj->vtbl->ungetChunk(sj, id, first);
    return available;
}

/* Moves up to len bytes from one line of a stream joint to the other; returns how many, as they come in one piece. */
// src: DW4 src/cri/sfdbuf.c sfbuf_MoveChunk
int sfbuf_MoveChunk(SfdSj *sj, int id, int len) {
    SfdSjChunk ck;
    int other = id == 0;
    sj->vtbl->getChunk(sj, id, len, &ck);
    sj->vtbl->putChunk(sj, other, &ck);
    return ck.len;
}

/* Nothing to write to in a frame buffer; returns 0. */
// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmGetWrite
int SFBUF_VfrmGetWrite(void) {
    return 0;
}

/* Tells the server that a frame was written. */
/* match: the do while (0) keeps the store ahead of the return value; without it the two change places. */
// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmAddWrite
int SFBUF_VfrmAddWrite(SfdPly *h, int index, int len) {
    do {
        h->pending = 1;
    } while (0);
    return 0;
}
