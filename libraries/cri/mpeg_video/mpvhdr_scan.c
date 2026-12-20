// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhdr_scan.c */
/* CRI MPV movie decoder: reading a picture's headers and the user data between them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c. */
#define mpv_DecPicHdr mpvhdec_DecPscSj
#define mpv_DecSeqHdr mpvhdec_DecShcSj
#define mpv_ReportError MPVERR_SetCode
#define mpv_StartLower MPVM2V_DecodePicAtr
#define mpvhook_SetUsrSj M2V_SetUsrSj
#define mpvhook_SetPicUsrBuf M2V_SetPicUsrBuf
#define mpvhook_DecodePicAtr M2V_DecodePicAtr
#define mpvhook_GetPicUsr M2V_GetPicUsr
#include "cri/mpv_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/stdlib_2.h"

extern char mpv_tag_idcprec[]; /* "IDCPREC" */
extern char mpv_tag_stccode[]; /* "STCCODE" */

/* Sets the stream joint that takes the user data of header level index, and the function called after each piece. */
// src: DW4 src/cri/mpvhdr.c MPV_SetUsrSj
void MPV_SetUsrSj(MpvHn *mpv, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj) {
    M2vUsrSj *ent = &mpv->bufEnt[index];

    ent->sj = sj;
    ent->fn = fn;
    ent->obj = obj;
}

/* Gives the picture user data buffer and how many bytes it holds; either pointer may be 0. */
// src: DW4 src/cri/mpvhdr.c MPV_GetPicUsr
void MPV_GetPicUsr(MpvHn *mpv, char **buf, int *len) {
    M2vPicUsr *usr = &mpv->picusr;

    if (buf != 0) {
        *buf = usr->buf;
    }
    if (len != 0) {
        *len = usr->len;
    }
}

int mpvhdec_GetCodec(MpvHn *mpv, SfdSjChunk *buf);
int mpvhdec_GetCurDelim(SfdSj *sj);
int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SfdSj *sj);
int mpv_DecSeqHdr(MpvHn *mpv, SfdSj *sj);
int mpvhdec_DecGscSj(MpvHn *mpv, SfdSj *sj);
int mpv_DecPicHdr(MpvHn *mpv, SfdSj *sj);
int mpvhdec_DecEscSj(MpvHn *mpv, SfdSj *sj, int type);
int mpvhdec_DecUdscSj(MpvHn *mpv, SfdSj *sj, int type);

/* Decodes the headers at the head of the stream joint, start code by start code, up to the first slice. */
// src: DW4 src/cri/mpvhdr.c MPV_DecodePicAtrSj
int MPV_DecodePicAtrSj(MpvHn *mpv, SfdSj *sj) {
    SfdSjChunk ck;
    SfdSjChunk head;
    int type;
    unsigned int kind;
    int err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020C);
    }
    mpv->picusr.len = 0;
    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
    sj->vtbl->ungetChunk(sj, 1, &ck);
    head.data = ck.data;
    head.len = ck.len;
    if (mpvhdec_GetCodec(mpv, &head) == 2) {
        return mpv_StartLower(mpv, sj);
    }
    type = 0;
    for (;;) {
        err = mpvhdec_RecoverSj(mpv, -1, sj);
        if (err != 0) {
            return mpv_ReportError(mpv, err);
        }
        kind = mpvhdec_GetCurDelim(sj);
        if (kind == 0 || (kind & 3) != 0) {
            break;
        }
        switch (kind) {
        case 64:
            type = 64;
            mpv_DecSeqHdr(mpv, sj);
            break;
        case 8:
            type = 8;
            mpvhdec_DecGscSj(mpv, sj);
            break;
        case 4:
            type = 4;
            mpv_DecPicHdr(mpv, sj);
            break;
        case 16:
            mpvhdec_DecEscSj(mpv, sj, type);
            break;
        case 32:
            mpvhdec_DecUdscSj(mpv, sj, type);
            break;
        }
    }
    return 0;
}

/* Decides once whether the stream is MPEG-1 (1) or MPEG-2 (2): MPEG-2 when the sequence header is
   followed by an extension. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_GetCodec
int mpvhdec_GetCodec(MpvHn *mpv, SfdSjChunk *buf) {
    char *p;
    int kind;

    if (mpv->strmType != 0) {
        return mpv->strmType;
    }
    p = MPV_SearchDelim(buf->data, buf->len, 64);
    if (p == 0) {
        return mpv->strmType;
    }
    p += 4;
    p = MPV_SearchDelim(p, buf->len - (p - buf->data), -1);
    if (p == 0) {
        return mpv->strmType;
    }
    kind = MPV_CheckDelim((unsigned char *)p);
    if (kind & 0x10) {
        mpv->strmType = 2;
    } else if (kind != 0) {
        mpv->strmType = 1;
    }
    return mpv->strmType;
}

int mpvhdec_DecSeqUdsc(MpvHn *mpv, char *buf, int size);

/* Copies the user data in data[0..len) into the stream joint registered for the current level, calls
   that level's callback, and keeps the CRI tags. Returns the tag scan's result, or -1 when the data holds no
   complete start-code-terminated block. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_AnalyUd
int mpvhdec_AnalyUd(MpvHn *mpv, char *data, int len) {
    int result = 0;
    MpvUdLevel level = mpv->usrDatLevel;
    int i;
    int incomplete;
    SfdSjChunk ck;
    SfdSjChunk ck2;
    SfdSj *sj;
    int n;

    for (i = 4; i < len - 3; i++) {
        if (MPV_CheckDelim((unsigned char *)(data + i)) != 0) {
            break;
        }
    }
    incomplete = -1;
    if (i != len - 3) {
        incomplete = 0;
    }
    if (level == MPV_UDLVL_SEQ) {
        result = mpvhdec_DecSeqUdsc(mpv, data, i);
    }
    sj = mpv->bufEnt[level].sj;
    if (sj != 0) {
        sj->vtbl->getChunk(sj, 0, i, &ck);
        memcpy(ck.data, data, ck.len);
        sj->vtbl->putChunk(sj, 1, &ck);
        if (ck.len < i) {
            sj->vtbl->getChunk(sj, 0, i - ck.len, &ck2);
            memcpy(ck2.data, data + ck.len, ck2.len);
            sj->vtbl->putChunk(sj, 1, &ck2);
        }
        if (mpv->bufEnt[level].fn != 0) {
            mpv->bufEnt[level].fn(mpv->bufEnt[level].obj, level);
        }
    }
    if (level == 3) {
        if (mpv->picusr.buf != 0) {
            n = mpv->picusr.size;
            if (i < n) {
                n = i;
            }
            mpv->picusr.len = n;
            memcpy(mpv->picusr.buf, data, n);
        }
    }
    if (result != 0) {
        return result;
    }
    return incomplete;
}

/* Reads the CRI tags in user data: "IDCPREC" sets the IDCT precision, "STCCODE" the time code. */
// src: DW4 src/cri/mpvhdr.c mpv_ScanUsrTags
int mpvhdec_DecSeqUdsc(MpvHn *mpv, char *buf, int size) {
    int n = size - 4;
    char *base = buf + 4;
    int i;
    char *p;

    for (i = 0; i < n; ) {
        p = base + i;
        i++;
        if (strncmp(p, mpv_tag_idcprec, 7) == 0) {
            mpv->idcPrec = atoi(p + 16) != 0 ? 3 : 0;
        }
        if (strncmp(p, mpv_tag_stccode, 7) == 0) {
            mpv->stc[0] = atoi(p + 16);
            mpv->stc[1] = atoi(p + 24);
            mpv->stc[2] = atoi(p + 32);
        }
        if (MPV_CheckDelim((unsigned char *)p) != 0) {
            break;
        }
    }
    return 0;
}

/* Skips to the next start code in mask; a pending skip request drops one picture first. Returns 0, or
   -2 / -3 when none is found. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_RecoverSj
int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SfdSj *sj) {
    MpvErrObj *err = &mpv->err;
    int has = mpv->cond[1];
    int result;
    int kind;

    if (mpv->skipReq != 0) {
        mpv->skipReq = 0;
        mpv->skipCnt += 1;
        err->skipReqCnt += 1;
        if (has == 0) {
            return -2;
        }
        err->skipPicCnt += 1;
    }
    result = (has == 0) ? -2 : -3;
    do {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & mask) {
            result = 0;
            break;
        }
    } while (MPV_MoveChunk(sj, 1, 4) == 4);
    return result;
}

/* Takes the extension start code and its data off the stream joint's input; the bit position inside the last byte
   is left in the handle. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_DecEscSj
int mpvhdec_DecEscSj(MpvHn *mpv, SfdSj *sj, int type) {
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    char *base;
    char *end;
    int bits;

    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    base = (char *)((int)ck->data & ~3);
    bits = (ck->data - base) * 8;
    base += 8;
    if (bits >= 32) {
        bits -= 32;
        base += 4;
    }
    mpv->bitOfs = bits & 7;
    end = base + ((bits - (bits & 7) + 7) >> 3);
    end -= 4;
    SJ_SplitChunk(ck, end - ck->data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    MPV_GoNextDelimSj(sj);
    return 0;
}

/* Takes the user data off the stream joint's input, passing it to mpvhdec_AnalyUd first. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_DecUdscSj
int mpvhdec_DecUdscSj(MpvHn *mpv, SfdSj *sj, int type) {
    SfdSjChunk *ck = &mpv->chunk;
    SfdSjChunk rest;
    char *base;
    char *end;
    int bits;
    int ret;

    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, ck);
    base = (char *)((int)ck->data & ~3);
    bits = (ck->data - base) * 8;
    base += 8;
    if (bits >= 32) {
        bits -= 32;
        base += 4;
    }
    ret = mpvhdec_AnalyUd(mpv, ck->data, mpv->chunk.len);
    mpv->bitOfs = bits & 7;
    end = base + ((bits - (bits & 7) + 7) >> 3);
    end -= 4;
    SJ_SplitChunk(ck, end - ck->data, ck, &rest);
    sj->vtbl->putChunk(sj, 0, ck);
    sj->vtbl->ungetChunk(sj, 1, &rest);
    MPV_GoNextDelimSj(sj);
    return ret;
}

void mpv_GetLowerInf(MpvHn *hn);

/* Hands the handle's four user-data sinks and the picture user buffer to the lower decoder, decodes one picture
   attribute record and publishes the lower decoder's picture data; -1 without a lower decoder. The retail code
   does not check the lower decoder's result (the donor returns -2 then). */
// src: DW4 src/cri/mpv.c mpv_StartLower
int MPVM2V_DecodePicAtr(MpvHn *hn, SfdSj *sj) {
    M2vUsrSj *ent;
    int i;

    if (mpvhook_IsInstalled() != 0) {
        for (i = 0, ent = hn->bufEnt; i < 4; i++) {
            mpvhook_SetUsrSj(hn->lower, i, ent->sj, ent->fn, ent->obj);
            ent++;
        }
        mpvhook_SetPicUsrBuf(hn->lower, hn->picusr.buf, hn->picusr.size);
        mpvhook_DecodePicAtr(hn->lower, sj);
        mpvhook_GetPicUsr(hn->lower, 0, &hn->picusr.len);
        mpv_GetLowerInf(hn);
        return 0;
    }
    return -1;
}

#ifdef NON_MATCHING /* 16 of 85 instructions differ, in load order only: the original copies picInf as 21 words
                       (lw/sw, three more saved registers); a struct copy here uses ldl/ldr, and field-by-field
                       copies with every order of the five stores get no closer than 16 */
/* Copies the lower decoder's picture attributes, bit rate, VBV buffer size (in 2048-byte units) and delay and the
   GOP's closed and broken-link flags into the handle. */
// src: DW4 src/cri/mpv.c mpv_GetLowerInf
void mpv_GetLowerInf(MpvHn *hn) {
    M2vPicAtr inf;
    int bitRate;
    int vbvSize, vbvDelay, reserved;
    int closedGop, brokenLink;

    M2V_GetPicAtr(hn->lower, &inf);
    M2V_GetBitRate(hn->lower, &bitRate);
    M2V_GetVbvBufSiz(hn->lower, &vbvSize, &vbvDelay, &reserved);
    M2V_GetLinkFlg(hn->lower, &closedGop, &brokenLink);
    hn->picInf = inf;
    hn->bitRate = bitRate;
    hn->vbvBufferSize = vbvSize / 2048;
    hn->vbvDelay = vbvDelay;
    hn->closedGop = closedGop;
    hn->brokenLink = brokenLink;
}
#endif
