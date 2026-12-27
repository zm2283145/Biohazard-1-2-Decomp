// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sfmpv.c */
/* CRI Sofdec video (SFMPV): the library's parameters, the start code search and the small parts of the module.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv.h"
#include "cri/string_2.h"

extern char sfmpv_work[];
extern SfdMpvCond sfmpv_para;
extern SfdMpvWorkBufs sfmpv_rfb_adr_tbl;
extern SfdMpvFrameBufs sfmpv_ta_adr_tbl;
extern int sfmpv_picusr_errcnt;
int sfmpv_ChkFatal(void);
int sfmpv_ExecServerSub(SfdPly *player);
int sfmpv_IsPrepFrmEnough(SfdPly *player);
int sfmpv_IsVbvEnough(SfdPly *player);
int sfmpv_ConcatSub(SfdPly *player);
void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream);
void sfmpv_AddRtotSj(SfdPly *player, int amount);
int sfmpv_GetTermSrc(SfdPly *player);
int sfmpv_AddReadSub(SfdPly *player, char *body);
int SFMPVF_IsTermDec(SfdPly *player);
int SFMPVF_GetNumFrm(SfdPly *player);

int sfmpv_discard_wsiz = 0;

int sfmpv_ptype_tbl[6] = {
    0, 1, 2, 3, 4, 0,
};

/* Sets the parameters of video decoders made from now on, with one block of memory for the reference frames and one
   for the output frames, both rounded up to 64 bytes. */
// src: DW4 src/cri/sfmpv.c SFD_SetMpvPara
void SFD_SetMpvPara(SfdMpvCond *cond) {
    sfmpv_para = *cond;
    sfmpv_para.rfb_adr = (char *)(((unsigned int)sfmpv_para.rfb_adr + 0x3F) & ~0x3F);
    sfmpv_para.ta_adr = (char *)(((unsigned int)sfmpv_para.ta_adr + 0x3F) & ~0x3F);
    memset(&sfmpv_rfb_adr_tbl, 0, 8);
    memset(&sfmpv_ta_adr_tbl, 0, 0x40);
}

/* As SFD_SetMpvPara, with the address of every reference frame (two) and output frame (up to 16) given. */
// src: DW4 src/cri/sfmpv.c SFD_SetMpvParaTbl
void SFD_SetMpvParaTbl(SfdMpvCond *cond, int *work, int *bufs) {
    int i;
    int count;
    sfmpv_para = *cond;
    sfmpv_para.rfb_adr = 0;
    sfmpv_para.ta_adr = 0;
    for (i = 0; i < 2; i++) {
        sfmpv_rfb_adr_tbl.w[i] = (work[i] + 63) & ~63;
    }
    count = cond->count;
    for (i = 0; i < 16; i++) {
        if (i < count) {
            sfmpv_ta_adr_tbl.w[i] = (bufs[i] + 63) & ~63;
        } else {
            sfmpv_ta_adr_tbl.w[i] = 0;
        }
    }
}

/* Lays the luma and chroma planes of a reference frame out from its size in whole macroblocks, starting at ta_adr. */
// src: DW4 src/cri/sfmpv.c SFD_MakeRfbInfo
void SFD_MakeRfbInfo(SfdMpvCond *cond, SfdPlanes *planes) {
    int columns = (cond->rfb_width + 15) / 16;
    int rows;
    int lumaBlocks = (columns * 16 + 63) / 64;
    int chromaBlocks;
    char *base;
    rows = (cond->rfb_height + 15) / 16;
    chromaBlocks = (columns * 8 + 63) / 64;
    base = cond->ta_adr;
    planes->lumaStride = lumaBlocks << 6;
    planes->chromaStride = chromaBlocks << 6;
    planes->base = base;
    planes->luma = base + ((lumaBlocks * rows) << 10);
    planes->chroma = planes->luma + ((chromaBlocks * rows) << 9);
}

/* Lays the luma and chroma planes of a frame of this size out at base. */
// src: DW4 src/cri/sfmpv.c SFD_CalcYccPlane
void SFD_CalcYccPlane(char *base, int width, int height, SfdPlanes *planes) {
    int columns = (width + 15) / 16;
    int rows;
    int lumaBlocks = (columns * 16 + 63) / 64;
    int chromaBlocks;
    rows = (height + 15) / 16;
    chromaBlocks = (columns * 8 + 63) / 64;
    planes->lumaStride = lumaBlocks << 6;
    planes->chromaStride = chromaBlocks << 6;
    planes->base = base;
    planes->luma = base + ((lumaBlocks * rows) << 10);
    planes->chroma = planes->luma + ((chromaBlocks * rows) << 9);
}

/* Gives how many decoded frames are waiting to be shown (-1 once all have been). */
// src: DW4 src/cri/sfmpv.c SFD_GetNumFrm
int SFD_GetNumFrm(void *sfd, int *out) {
    SfdPly *player = sfd;
    *out = 0;
    if (SFLIB_CheckHn(player) != 0) {
        return sfd_ReportError(0, 0xFF000182);
    }
    *out = SFMPVF_GetNumFrm(player);
    return 0;
}

/* Sets up the video part of the library and clears its parameters. */
// src: DW4 src/cri/sfmpv.c SFMPV_Init
int SFMPV_Init(void) {
    int result;
    SFMPVP_Init();
    if (sfmpv_ChkFatal() != 0) {
        /* The EE short-loop workaround pads this empty loop with nops. */
        for (;;) {
        }
    }
    result = MPV_Init(8, sfmpv_work);
    if (result != 0) {
        return sfd_ReportError(0, (result == (int)0xFF03FF05) ? 0xFF000F13 : 0xFF000F01);
    }
    memset(&sfmpv_para, 0, 36);
    memset(&sfmpv_rfb_adr_tbl, 0, 8);
    memset(&sfmpv_ta_adr_tbl, 0, 64);
    sfmpv_discard_wsiz = 0;
    return 0;
}

/* Would report a fatal fault that stops SFMPV_Init: never, in this version. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkFatal
int sfmpv_ChkFatal(void) {
    return 0;
}

/* Closes the video part of the library. */
// src: DW4 src/cri/sfmpv.c SFMPV_Finish
int SFMPV_Finish(void) {
    MPV_Finish();
    return 0;
}

/* The video part's share of one server call. */
// src: DW4 src/cri/sfmpv.c SFMPV_ExecServer
void SFMPV_ExecServer(SfdPly *player) {
    sfmpv_ExecServerSub(player);
}

/* Sets decoder condition 5 from the movie's colour type, when condition 28 asks for it: 1 for type 0, else 0. Nothing
   is set while the type is not known (-1). */
// src: DW4 src/cri/sfmpv.c sfmpv_SetCondY16
void sfmpv_SetCondY16(SfdPly *player) {
    int value;
    int mode;
    if (SFSET_GetCond(player, 28) == 0) {
        return;
    }
    value = SFHDS_GetColType(player);
    if (value == 0) {
        mode = 1;
    } else if (value > 0) {
        mode = 0;
    } else if (value == -1) {
        return;
    } else {
        mode = 0;
    }
    SFD_SetMpvCond(player, 5, mode);
}

/* Whether the video is ready to play: decoding has ended, or enough frames and enough input are there. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepEnd
int sfmpv_IsPrepEnd(SfdPly *player) {
    if ((SFMPVF_IsTermDec(player) != 0) || ((sfmpv_IsPrepFrmEnough(player) != 0) && (sfmpv_IsVbvEnough(player) != 0))) {
        return 1;
    }
    return 0;
}

/* How far addr is from the read position of the ring; 0 when it is not in the readable data. */
// src: DW4 src/cri/sfmpv.c sfmpv_CalcDistance
int sfmpv_CalcDistance(SfdBufStat *ring, char *addr) {
    int offset;
    if (addr >= ring->ck0.data && addr < ring->ck0.data + ring->ck0.len) {
        offset = addr - ring->ck0.data;
    } else if (addr >= ring->ck1.data && addr < ring->ck1.data + ring->ck1.len) {
        offset = addr - ring->ck1.data + ring->ck0.len;
    } else {
        offset = 0;
    }
    return offset;
}

/* Searches the readable data of the ring (two chunks) for a start code in mask, including one that crosses the wrap;
   gives its address, and its kind in *code, or 0. */
// src: DW4 src/cri/sfmpv.c sfmpv_SearchDelim
char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code) {
    char tmp[8];
    char *p;
    int n1;
    int n2;
    int i;
    int c;

    *code = 0;
    p = MPV_SearchDelim(ring->ck0.data, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    if (ring->ck1.len == 0) {
        return 0;
    }
    n1 = (ring->ck0.len < 3) ? ring->ck0.len : 3;
    n2 = (ring->ck1.len < 3) ? ring->ck1.len : 3;
    memcpy(tmp, ring->ck0.data + ring->ck0.len - n1, n1);
    memcpy(tmp + n1, ring->ck1.data, n2);
    for (i = 0; i < n1 + n2 - 3; i++) {
        c = MPV_CheckDelim(&tmp[i]);
        if (c & mask) {
            *code = c;
            return ring->ck0.data + ring->ck0.len - n1 + i;
        }
    }
    p = MPV_SearchDelim(ring->ck1.data, ring->ck1.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}

/* The same search backwards from the end of the readable data. */
// src: DW4 src/cri/sfmpv.c sfmpv_BsearchDelim
char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, SfdDelim *code) {
    char tmp[8];
    char *p;
    int n1;
    int n2;
    int i;
    int c;

    *code = 0;
    if (ring->ck1.len != 0) {
        p = MPV_BsearchDelim(ring->ck1.data + ring->ck1.len, ring->ck1.len, mask);
        if (p != 0) {
            *code = MPV_CheckDelim(p);
            return p;
        }
        n1 = (ring->ck0.len < 3) ? ring->ck0.len : 3;
        n2 = (ring->ck1.len < 3) ? ring->ck1.len : 3;
        memcpy(tmp, ring->ck0.data + ring->ck0.len - n1, n1);
        memcpy(tmp + n1, ring->ck1.data, n2);
        for (i = 0; i < n1 + n2 - 3; i++) {
            c = MPV_CheckDelim(&tmp[i]);
            if (c & mask) {
                *code = c;
                return ring->ck0.data + ring->ck0.len - n1 + i;
            }
        }
    }
    p = MPV_BsearchDelim(ring->ck0.data + ring->ck0.len, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}

/* Joins the next stream on: updates the times, then drops the end codes in front of it. */
// src: DW4 src/cri/sfmpv.c sfmpv_Concat
int sfmpv_Concat(SfdPly *player, SfdSj *stream) {
    if (sfmpv_ConcatSub(player) == -1) {
        return -1;
    }
    sfmpv_DiscardSec(player, stream);
    return 0;
}

/* Drops the sequence end codes at the front of the video input. */
// src: DW4 src/cri/sfmpv.c sfmpv_DiscardSec
void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream) {
    SfdSjChunk ck;
    for (;;) {
        stream->vtbl->getChunk(stream, 1, 4, &ck);
        if (ck.len != 4 || MPV_CheckDelim((const unsigned char *)ck.data) != 128) {
            break;
        }
        stream->vtbl->putChunk(stream, 0, &ck);
        sfmpv_AddRtotSj(player, 4);
    }
    stream->vtbl->ungetChunk(stream, 1, &ck);
}

/* Whether the video has ended here: at a sequence end code, or when the input has ended and less than 5 bytes are
   left. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsTerm
int sfmpv_IsTerm(SfdPly *player, int level, int kind) {
    if (kind == 128) {
        return 1;
    }
    if (level < 5 && sfmpv_GetTermSrc(player) == 1) {
        return 1;
    }
    return 0;
}

/* Takes the picture size, frame rate, bit rate and VBV size over into the movie's information. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetMvInf
void sfmpv_SetMvInf(SfdMvInf *geom, int bitRate, M2vPicAtr *pic, int vbvSize) {
    geom->width = pic->horizontal_size;
    geom->height = pic->vertical_size;
    geom->mbWidth = pic->mb_width;
    geom->mbHeight = pic->mb_height;
    geom->frameRate = pic->frame_rate_code;
    geom->bitRate = bitRate;
    geom->vbvSize = vbvSize;
}

/* Looks at the next picture in the input without taking it: its type and, for type 3, the user data between its
   header and the first slice. Anything broken is only counted. */
// src: DW4 src/cri/sfmpv.c sfmpv_PeekPicUsr
void sfmpv_PeekPicUsr(SfdSj *source, int *kind, char **data, int *size) {
    SfdSjChunk chunk;
    char *seq;
    char *pic;
    char *ext;
    int rest;

    *kind = 0;
    *data = 0;
    *size = 0;
    source->vtbl->getChunk(source, 1, 0x7FFFFFFF, &chunk);
    seq = MPV_SearchDelim(chunk.data, chunk.len, 204);
    if (seq == 0) {
        sfmpv_picusr_errcnt++;
    } else {
        if ((MPV_CheckDelim(seq) & 4) != 0) {
            if (chunk.len < seq - chunk.data + 6) {
                sfmpv_picusr_errcnt++;
            } else {
                *kind = sfmpv_ptype_tbl[(seq[5] >> 3) & 7];
                if (*kind == 3) {
                    rest = chunk.data - seq + chunk.len;
                    pic = MPV_SearchDelim(seq, rest, 34);
                    if (pic != 0 && (MPV_CheckDelim(pic) & 0x20) != 0) {
                        ext = MPV_SearchDelim(seq, rest, 2);
                        if (ext == 0) {
                            sfmpv_picusr_errcnt++;
                        } else {
                            *data = pic;
                            *size = ext - pic;
                        }
                    }
                }
            }
        }
    }
    source->vtbl->ungetChunk(source, 1, &chunk);
}

/* Copies a picture's user data and its length. */
// src: DW4 src/cri/sfmpv.c sfmpv_CopyPicUsr
void sfmpv_CopyPicUsr(SfdSjChunk *dst, SfdSjChunk *src) {
    memcpy(dst->data, src->data, src->len);
    dst->len = src->len;
}

/* Whether the parameters can be used: 1 to 16 output frames, each with an address. 0 if so, else -1. */
// src: DW4 src/cri/sfmpv.c sfmpv_CheckMpvPara
int sfmpv_CheckMpvPara(void) {
    int i;
    if ((unsigned int)(sfmpv_para.count - 1) >= 16) {
        return -1;
    }
    if (sfmpv_para.rfb_adr == 0 || sfmpv_para.ta_adr == 0) {
        for (i = 0; i < 2; i++) {
            if (sfmpv_rfb_adr_tbl.w[i] == 0) {
                return -1;
            }
        }
        for (i = 0; i < sfmpv_para.count; i++) {
            if (sfmpv_ta_adr_tbl.w[i] == 0) {
                return -1;
            }
        }
    }
    return 0;
}

/* Clears the buffers for the pictures' user data. */
// src: DW4 src/cri/sfmpv.c sfmpv_InitPicUsr
void sfmpv_InitPicUsr(SfdBufPool *pool) {
    int i;
    pool->base = 0;
    pool->count = 0;
    pool->size = 0;
    pool->slot[0].data = 0;
    pool->slot[0].len = 0;
    pool->slot[1].data = 0;
    pool->slot[1].len = 0;
    for (i = 0; i < 16; i++) {
        pool->slot[i + 2].data = 0;
        pool->slot[i + 2].len = 0;
    }
}

/* Frees a video decoder. */
// src: DW4 src/cri/sfmpv.c sfmpv_DestroySub
int sfmpv_DestroySub(void *handle) {
    return MPV_Destroy(handle);
}

/* Standby needs nothing of the video part. */
// src: DW4 src/cri/sfmpv.c SFMPV_Standby
int SFMPV_Standby(void) {
    return 0;
}

/* Reports an error: nothing writes to the video part through the module table. */
// src: DW4 src/cri/sfmpv.c SFMPV_GetWrite
void SFMPV_GetWrite(SfdPly *player) {
    sfd_ReportError(player, 0xFF000F0D);
}

/* Reports the same error. */
// src: DW4 src/cri/sfmpv.c SFMPV_AddWrite
void SFMPV_AddWrite(SfdPly *player) {
    sfd_ReportError(player, 0xFF000F0D);
}

/* Takes back a frame that has been shown, with the library locked. */
// src: DW4 src/cri/sfmpv.c SFMPV_AddRead
int SFMPV_AddRead(SfdPly *player, char *body) {
    char guard[16];
    int result;
    sfd_Lock(guard);
    result = sfmpv_AddReadSub(player, body);
    sfd_Unlock(guard);
    return result;
}

/* Marks a frame as free. */
// src: DW4 src/cri/sfmpv.c SFMPVF_FreeFrm
void SFMPVF_FreeFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 0;
    }
}

/* Marks a frame as waiting to be shown. */
// src: DW4 src/cri/sfmpv.c SFMPVF_StbyFrm
void SFMPVF_StbyFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 2;
    }
}

/* Marks a frame as waiting to be shown and still needed as a reference. */
// src: DW4 src/cri/sfmpv.c SFMPVF_RefStbyFrm
void SFMPVF_RefStbyFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 4;
    }
}

/* A frame has been shown: it stays as a reference if it is one, else it is free. */
// src: DW4 src/cri/sfmpv.c SFMPVF_EndDrawFrm
void SFMPVF_EndDrawFrm(SfdSlot *slot) {
    if (slot != 0) {
        if (slot->state == 4) {
            slot->state = 3;
        } else {
            slot->state = 0;
        }
    }
}

/* A frame is no longer a reference: it stays if it still waits to be shown, else it is free. */
// src: DW4 src/cri/sfmpv.c SFMPVF_EndRefFrm
void SFMPVF_EndRefFrm(SfdSlot *slot) {
    if (slot != 0) {
        if (slot->state == 4) {
            slot->state = 2;
        } else {
            slot->state = 0;
        }
    }
}

/* Adds to the count of bytes read from the video input. */
void sfmpv_AddRtotSj(SfdPly *player, int amount) {
    SFBUF_AddRtotSj(player, player->trn[2].bufIn, amount);
}

/* Reports a decoder error, except 0, -2 and -3. */
void sfmpv_ErrFn(void *hn, unsigned int code) {
    switch (code) {
    case 0:
    case 0xFFFFFFFE:
    case 0xFFFFFFFD:
        return;
    }
    sfd_ReportError(hn, code);
}
