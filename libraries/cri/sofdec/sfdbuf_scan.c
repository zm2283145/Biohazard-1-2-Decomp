// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_scan.c */
/* CRI Sofdec buffers (SFBUF): supplies, user outputs, delimiters, totals, audio rings and frames.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct SfdBufAringInf {
    char *buf;          /* 0 */
    int size;           /* 4: up to 8 the samples are bytes, else halfwords */
    int xsize;          /* 8 */
    int len[2];         /* 12: the two areas' lengths in samples */
    char *ptr[2][2];    /* 20: [area][channel] */
    int wtot;           /* 36 */
    int rtot;           /* 40 */
} SfdBufAringInf;

void sfbuf_SetSupSj(SfdBufRing *body, void *src, SfdBufEnt *ent, int flag);

/* Frees a ring buffer's stream joint. */
// src: DW4 src/cri/sfdbuf.c sfbuf_DestroySjSub
void sfbuf_DestroySjSub(SfdPly *h, int index) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufInf *inf = &ent->u.ring.sup;
    SfdSj *sj;
    if (ent->mode == 5) {
        sj = inf->sj;
        if (sj != 0) {
            sj->vtbl->destroy(sj);
            inf->sj = 0;
        }
    }
}

/* Gives an audio ring its sample format: the bits and the channels, each channel with its part of the area. */
// src: DW4 src/cri/sfdbuf.c SFBUF_FixAringBuf
void SFBUF_FixAringBuf(SfdPly *h, int index, int bits, int count, int value) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body = &ent->u.aring;
    SfdBufInf *inf = &body->sup;
    int size;
    char *data;
    int bytes;
    size = (int)inf->sj;
    data = inf->data;
    if (count >= 2) {
        size /= count;
    }
    bytes = (bits + 7) / 8;
    inf->size = bits;
    inf->xsize = count;
    inf->buf = (char *)value;
    inf->p0 = data;
    body->ch1.pos = data + size;
    body->ch1.len = size / bytes;
}

/* Puts a supply into a buffer that has no memory of its own; any other is an error. */
// src: DW4 src/cri/sfdbuf.c sfbuf_SetSupplySjSub
int sfbuf_SetSupplySjSub(SfdPly *h, SfdBufInf *inf, int index) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufRing *body = &ent->u.ring;
    if (ent->mode != 4) {
        return sfd_ReportError(h, 0xFF000409);
    }
    sfbuf_SetSupSj(body, inf, ent, inf->sj != 0);
    return 0;
}

/* Sets one user output. */
// src: DW4 src/cri/sfdbuf.c SFBUF_SetUoch
void SFBUF_SetUoch(void *sfd, int index, int slot, void *uoch) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdUoch *slots = ent->u.uoch;

    slots += slot;      /* match: with &slots[slot] the two parts of the address are added the other way round */
    memcpy(slots, uoch, sizeof(SfdUoch));
}

/* Reads one user output. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetUoch
void SFBUF_GetUoch(void *sfd, int index, int slot, void *uoch) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdUoch *slots = ent->u.uoch;

    slots += slot;      /* match: as in SFBUF_SetUoch */
    memcpy(uoch, slots, sizeof(SfdUoch));
}

/* A ring buffer's stream joint. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetRingSj
void SFBUF_GetRingSj(SfdPly *h, int index, SfdSj **out) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    *out = ent->u.ring.sup.sj;
}

/* The delimiter the reader has found and the end of the data searched for it. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetDlm
void SFBUF_RingGetDlm(void *sfd, int index, char **pos, char **end) {
    SfdPly *h = sfd;
    int lock;
    SfdBufDlm *cur = &h->buf[index].u.ring.dlm;
    sfd_Lock(&lock);
    *pos = cur->pos;
    *end = cur->end;
    sfd_Unlock(&lock);
}

/* Keeps the delimiter the reader has found and the end of the data searched for it. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingSetDlm
void SFBUF_RingSetDlm(void *sfd, int index, char *pos, char *end) {
    SfdPly *h = sfd;
    int lock;
    SfdBufDlm *cur = &h->buf[index].u.ring.dlm;
    sfd_Lock(&lock);
    cur->pos = pos;
    cur->end = end;
    sfd_Unlock(&lock);
}

/* How many bytes were written to a ring buffer in all. When only reads were counted, that is the read total and what is
   left. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetWTot
int SFBUF_GetWTot(void *sfd, int index) {
    SfdPly *h = sfd;
    int lock;
    SfdBufRing *body = &h->buf[index].u.ring;
    int count;
    int pending;
    sfd_Lock(&lock);
    count = body->wtot;
    pending = body->rtot;
    if (count == 0 && pending != 0) {
        count = pending + body->sup.sj->vtbl->getNumData(body->sup.sj, 1);
    }
    if (count < 0) {
        count = 0x7FFFFFFF;
    }
    sfd_Unlock(&lock);
    return count;
}

/* A ring buffer's stream joint; a buffer not in use is an error. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetSj
int SFBUF_RingGetSj(void *sfd, int index, SfdSj **out) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent;
    *out = 0;
    ent = &ents[index];
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    *out = ent->u.ring.sup.sj;
    return 0;
}

/* Counts bytes that were read straight from the stream joint. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AddRtotSj
void SFBUF_AddRtotSj(void *sfd, int index, int len) {
    SfdPly *h = sfd;
    SfdBufRing *body = &h->buf[index].u.ring;
    if (body->rtot >= 0) {
        body->rtot += len;
    }
}

/* Moves the write position of an audio ring n samples on; passing the reader is an error. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AringAddWrite
int SFBUF_AringAddWrite(SfdPly *h, int index, int n) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    int ret = 0;
    int pos;
    if (n == 0) {
        return 0;
    }
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    pos = body->wpos + n;
    body->wpos = pos;
    if (pos >= body->ch1.len) {
        body->wpos = pos - body->ch1.len;
    }
    body->wtot += n;
    if (body->rtot + body->ch1.len < body->wtot) {
        ret = sfd_ReportError(h, 0xFF000406);
    }
    h->pending = 1;
    sfd_Unlock(&lock);
    return ret;
}

/* The free space of an audio ring: up to two pieces for each channel. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AringGetWrite
int SFBUF_AringGetWrite(SfdPly *h, int index, SfdBufAringInf *ar) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    char *buf;
    char *ch0;
    char *ch1;
    int size;
    int xsize;
    int len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    buf = body->sup.buf;
    size = body->sup.size;
    xsize = body->sup.xsize;
    ch0 = body->sup.p0;
    ch1 = body->ch1.pos;
    len = body->ch1.len;
    wpos = body->wpos;
    rpos = body->rpos;
    wtot = body->wtot;
    rtot = body->rtot;
    sfd_Unlock(&lock);
    ar->buf = buf;
    ar->size = size;
    ar->xsize = xsize;
    ar->wtot = wtot;
    ar->rtot = rtot;
    if (wtot >= rtot + len) {
        ar->len[0] = 0;
        ar->ptr[0][0] = 0;
        ar->ptr[0][1] = 0;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else if (wpos < rpos) {
        ar->len[0] = rpos - wpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + wpos : ch0 + wpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + wpos : ch1 + wpos * 2;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else {
        ar->len[0] = len - wpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + wpos : ch0 + wpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + wpos : ch1 + wpos * 2;
        ar->len[1] = rpos;
        ar->ptr[1][0] = ch0;
        ar->ptr[1][1] = ch1;
    }
    return 0;
}

/* The samples in an audio ring: up to two pieces for each channel. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AringGetRead
int SFBUF_AringGetRead(SfdPly *h, int index, SfdBufAringInf *ar) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    char *buf;
    char *ch0;
    char *ch1;
    int size;
    int xsize;
    int len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    buf = body->sup.buf;
    size = body->sup.size;
    xsize = body->sup.xsize;
    ch0 = body->sup.p0;
    ch1 = body->ch1.pos;
    len = body->ch1.len;
    wpos = body->wpos;
    rpos = body->rpos;
    wtot = body->wtot;
    rtot = body->rtot;
    sfd_Unlock(&lock);
    ar->buf = buf;
    ar->size = size;
    ar->xsize = xsize;
    ar->wtot = wtot;
    ar->rtot = rtot;
    if (rtot >= wtot) {
        ar->len[0] = 0;
        ar->ptr[0][0] = 0;
        ar->ptr[0][1] = 0;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else if (rpos < wpos) {
        ar->len[0] = wpos - rpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + rpos : ch0 + rpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + rpos : ch1 + rpos * 2;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else {
        ar->len[0] = len - rpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + rpos : ch0 + rpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + rpos : ch1 + rpos * 2;
        ar->len[1] = wpos;
        ar->ptr[1][0] = ch0;
        ar->ptr[1][1] = ch1;
    }
    return 0;
}

/* Moves the read position of an audio ring n samples on; passing the writer is an error. */
// src: DW4 src/cri/sfdbuf.c SFBUF_AringAddRead
int SFBUF_AringAddRead(SfdPly *h, int index, int n) {
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    int ret = 0;
    int pos;
    if (n == 0) {
        return 0;
    }
    if (ent->used == 0) {
        return sfd_ReportError(h, 0xFF000401);
    }
    body = &ent->u.aring;
    sfd_Lock(&lock);
    pos = body->rpos + n;
    body->rpos = pos;
    if (pos >= body->ch1.len) {
        body->rpos = pos - body->ch1.len;
    }
    body->rtot += n;
    if (body->wtot < body->rtot) {
        ret = sfd_ReportError(h, 0xFF000407);
    }
    h->pending = 1;
    sfd_Unlock(&lock);
    return ret;
}

/* Gets the next frame from the element that makes them, when the buffer has no memory of its own. */
// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmGetRead
int SFBUF_VfrmGetRead(void *sfd, int index, SfdFrameInfo **frm) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    if (ent->used == 0) {
        return SFTRN_CallTrtTrif(h, ent->inTr, 11, (int)frm, 0);
    }
    return 0;
}

/* Gives a frame back to the element that made it, when the buffer has no memory of its own. */
// src: DW4 src/cri/sfdbuf.c SFBUF_VfrmAddRead
int SFBUF_VfrmAddRead(void *sfd, int index, SfdFrameInfo *frm) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    int result = 0;
    if (ent->used == 0) {
        result = SFTRN_CallTrtTrif(h, ent->inTr, 12, (int)frm, 0);
    }
    h->pending = 1;
    return result;
}

/* Whether a buffer is marked as prepared. */
// src: DW4 src/cri/sfdbuf.c SFBUF_GetPrepFlg
int SFBUF_GetPrepFlg(void *sfd, int index) {
    SfdPly *h = sfd;
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    return ent->prepFlg;
}
