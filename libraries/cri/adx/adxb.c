// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxb.c */
/* CRI ADX decoder (ADXB): choosing the header reader, the handle's settings and the decode step of ADX blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c. */
/* likely: ADXB_EvokeDecode, ADXB_EndDecode (high; DW4's code) */
#define ADXB_EvokeDecode admit_ADXB_predictor_block_count_against_input_output_and_sample_budgets_candidate
#define ADXB_EndDecode collect_ADX_predictor_result_and_copy_PCM_wrap_overflow_candidate
#define adxb_key0 adxb_def_k0
#define adxb_key1 adxb_def_km
#define adxb_key2 adxb_def_ka
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/skg.h"
#include "cri/string_2.h"

#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))

extern unsigned short adxb_key0;
extern unsigned short adxb_key1;
extern unsigned short adxb_key2;

void ADXB_EvokeDecode(AdxbObj *adxb);
void ADXB_EndDecode(AdxbObj *adxb);

/* Where the next samples go when no function is registered: the handle's own buffer, position, free room and the
   samples left. */
// src: DW4 src/cri/adxb.c adxb_DefGetWr
short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest) {
    AdxbObj *obj = adxb;

    *wpos = obj->curwpos;
    *room = obj->pcmbsize - obj->curwpos;
    *rest = obj->total_nsmpl - obj->total_ndecsmpl;
    return obj->pcmbuf;
}

/* Counts b written samples when no function is registered. */
// src: DW4 src/cri/adxb.c adxb_DefAddWr
void adxb_DefAddWr(void *adxb, int a, int b) {
    AdxbObj *obj = adxb;

    obj->curwpos += b;
    obj->total_ndecsmpl += b;
}

/* Reads the header of any sound ADXB knows (ADX, SPSD, WAV, AIFF, AU, AC-3); -1 for anything else. */
// src: DW4 src/cri/adxb.c ADXB_DecodeHeader
int ADXB_DecodeHeader(AdxbObj *dec, unsigned char *hdr, int size) {
    if (SWAP16(*(unsigned short *)hdr) == 0x8000) {  /* the ADX mark is read as one halfword */
        return ADXB_DecodeHeaderAdx(dec, hdr, size);
    }
    if (ADXB_CheckSpsd(hdr) != 0) {
        return ADXB_DecodeHeaderSpsd(dec, hdr, size);
    }
    if (ADXB_CheckWav(hdr) != 0) {
        return ADXB_DecodeHeaderWav(dec, hdr, size);
    }
    if (ADXB_CheckAiff(hdr) != 0) {
        return ADXB_DecodeHeaderAiff(dec, hdr, size);
    }
    if (ADXB_CheckAu(hdr) != 0) {
        return ADXB_DecodeHeaderAu(dec, hdr, size);
    }
    if (ADXB_CheckAc3(hdr) != 0) {
        return ADXB_DecodeHeaderAc3(dec, hdr, size);
    }
    return -1;
}

/* Registers the function that says where the next samples go. */
// src: DW4 src/cri/adxb.c ADXB_EntryGetWrFunc
void ADXB_EntryGetWrFunc(AdxbObj *obj, AdxbGetWrFunc cb, void *arg) {
    obj->getwrfunc = cb;
    obj->getwrobj = arg;
}

/* Registers the function that is told what was written. */
// src: DW4 src/cri/adxb.c ADXB_EntryAddWrFunc
void ADXB_EntryAddWrFunc(AdxbObj *obj, AdxbAddWrFunc cb, void *arg) {
    obj->addwrfunc = cb;
    obj->addwrobj = arg;
}

/* The buffer the samples are written to. */
// src: DW4 src/cri/adxb.c ADXB_GetPcmBuf
short *ADXB_GetPcmBuf(AdxbObj *obj) {
    return obj->pcmbuf;
}

/* The sound's format (ADXB_FORMAT_*). */
// src: DW4 src/cri/adxb.c ADXB_GetFormat
int ADXB_GetFormat(AdxbObj *obj) {
    return obj->fmttype;
}

/* The sound's sampling rate. */
// src: DW4 src/cri/adxb.c ADXB_GetSfreq
int ADXB_GetSfreq(AdxbObj *obj) {
    return obj->sfreq;
}

/* The bits of a sample in the file. */
// src: DW4 src/cri/adxb.c ADXB_GetFmtBps
int ADXB_GetFmtBps(AdxbObj *obj) {
    return obj->bps;
}

/* The samples in a block. */
// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int ADXB_GetBlkSmpl(AdxbObj *obj) {
    return obj->blknsmpl;
}

/* Sets the key every new sound starts with, made from a text. */
// src: DW4 src/cri/adxb.c ADXB_SetDefExtString
void ADXB_SetDefExtString(const char *text) {
    SKG_GenerateKey(text, strlen(text), &adxb_key0, &adxb_key1, &adxb_key2);
}

/* Makes a decoder that has finished its data ready for the next. */
// src: DW4 src/cri/adxb.c ADXB_Reset
void ADXB_Reset(AdxbObj *obj) {
    if (obj->stat == 3) {
        ADXPD_Reset(obj->xpd);
        obj->curwpos = 0;
        obj->stat = 0;
    }
}

/* The bytes the last step decoded. */
// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
int ADXB_GetDecDtLen(AdxbObj *obj) {
    return obj->ndeclen;
}

/* The samples the last step decoded. */
// src: DW4 src/cri/adxb.c ADXB_GetDecNumSmpl
int ADXB_GetDecNumSmpl(AdxbObj *obj) {
    return obj->ndecsmpl;
}

/* The handle's expander. */
// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj) {
    return obj->xpd;
}

/* Starts the expander on n stereo blocks, left and right to their own buffers. */
// src: DW4 src/cri/adxb.c ADXB_EvokeExpandSte
void ADXB_EvokeExpandSte(AdxbObj *obj, int n) {
    short *obufl;
    AdxPdObj *pd;
    AdxDecPara *buf;
    buf = &obj->dp;
    pd = obj->xpd;
    obufl = buf->pcmbuf + buf->wpos;
    ADXPD_EntrySte(pd, (unsigned char *)obj->dp.ibuf, n * 2, obufl, obufl + buf->pcmbdist);
    ADXPD_Start(pd);
}

/* Copies count samples. */
// src: DW4 src/cri/adxb.c memcpy2
void memcpy2(short *dst, short *src, int count) {
    while (count > 0) {
        *dst++ = *src++;
        count--;
    }
}

/* Copies what both channels wrote past the end of the buffer back to its start. */
// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufSte
void ADXB_CopyExtraBufSte(short *buffer, int offset, int second, int count) {
    memcpy2(buffer, buffer + offset, count);
    memcpy2(buffer + second, buffer + (second + offset), count);
}

/* Copies what was written past the end of the buffer back to its start. */
// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufMono
void ADXB_CopyExtraBufMono(short *buffer, int offset, int unused, int count) {
    memcpy2(buffer, buffer + offset, count);
}

/* One step of an ADX block decoder: starts a decode into the output's free space when idle, and hands the decoded
   samples on when the expander is done. */
// src: DW4 src/cri/adxb.c ADXB_ExecOneAdx
void ADXB_ExecOneAdx(AdxbObj *w) {
    if (w->stat == 1) {
        if (ADXPD_GetStat(w->xpd) == 0) {
            w->getwrfunc(w->getwrobj, &w->dp.wpos, &w->dp.nroom, &w->dp.lp_nsmpl);
            ADXB_EvokeDecode(w);
            w->stat = 2;
        }
    }
    if (w->stat == 2) {
        ADXPD_ExecHndl(w->xpd);
        if (ADXPD_GetStat(w->xpd) == 3) {
            ADXB_EndDecode(w);
            ADXPD_Reset(w->xpd);
            w->addwrfunc(w->addwrobj, w->ndeclen, w->ndecsmpl);
            w->stat = 3;
        }
    }
}

/* Ends the decode of one block run: takes the expander's block count, advances the write position by what was decoded
   (less the samples the last block holds past the loop's end) and, past the end of the buffer, copies the overflow
   back to its start. */
// src: DW4 src/cri/adxb.c ADXB_EndDecode
void ADXB_EndDecode(AdxbObj *adxb) {
    AdxDecPara *buf = &adxb->dp;
    int blksmpl;
    int nch;
    int end;
    int rest;
    int endblk;
    int nblk;
    int nsmpl;
    int pos;
    int size;
    int dist;
    int blklen;
    short *pcm;

    blksmpl = buf->blknsmpl;
    end = buf->lp_nsmpl + blksmpl - 1;
    size = adxb->pcmbsize;
    pcm = buf->pcmbuf;
    dist = adxb->pcmbdist;
    blklen = buf->blksize;
    endblk = end / blksmpl;
    rest = blksmpl - end % blksmpl - 1;
    pos = buf->wpos;
    nblk = ADXPD_GetNumBlk(adxb->xpd);
    nch = buf->nch;
    nsmpl = nblk * blksmpl / nch;
    nsmpl = (nblk < endblk * nch) ? nsmpl : nsmpl - rest;
    pos += nsmpl;
    adxb->ndeclen = nblk * blklen;
    adxb->ndecsmpl = nsmpl;
    if (pos >= size) {
        pos -= size;
        if (buf->nch == 2) {
            ADXB_CopyExtraBufSte(pcm, size, dist, pos);
        } else {
            ADXB_CopyExtraBufMono(pcm, size, dist, pos);
        }
    }
}
