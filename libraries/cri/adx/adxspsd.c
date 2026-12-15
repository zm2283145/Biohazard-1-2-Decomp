// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxspsd.c */
/* CRI ADX decoder: SPSD files, reading their header and their 16-bit samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxspsd.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct AdxbSpsdHeader {
    char pad0[7];
    unsigned char hdr_units;
    unsigned char codec;
    unsigned char chmask;
    char pad10[2];
    int data_size;
    char pad16[26];
    unsigned short sfreq;
} AdxbSpsdHeader;

extern char D_0021B838[];

/* The header's values in ADX_DecodeInfo's form, plus the sample format; returns 0. The sizes the switch finds for
   8-bit and 4-bit samples are written over at the end: every file is taken as 16-bit. */
// src: DW4 src/cri/adxspsd.c ADX_DecodeInfoSpsd
int ADX_DecodeInfoSpsd(AdxbSpsdHeader *hdr, int size, short *hdrlen, signed char *type, signed char *bits,
                       signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl,
                       short *pcm_fmt) {
    *hdrlen = hdr->hdr_units << 4;
    *nch = (hdr->chmask & 3) + 1;
    *sfreq = hdr->sfreq;
    switch (hdr->codec) {
    case 0:
        *bits = 16;
        *blklen = *nch * 2;
        *blksmpl = 1;
        *pcm_fmt = 0;
        *nsmpl = hdr->data_size / 2;
        break;
    case 1:
        *bits = 8;
        {
            int ch = *nch; /* match: here and below, *blklen = *nch takes other registers */
            *blklen = ch;
        }
        *blksmpl = 1;
        *pcm_fmt = 1;
        *nsmpl = hdr->data_size;
        break;
    case 2:
    case 3:
        *bits = 4;
        {
            int ch = *nch;
            *blklen = ch;
        }
        *blksmpl = 2;
        *pcm_fmt = 2;
        *nsmpl = hdr->data_size * 2;
        break;
    }
    *blklen = 2;
    *blksmpl = 1;
    *nsmpl = hdr->data_size / 2;
    *bits = 16;
    *type = -1;
    return 0;
}

/* One decode step of 16-bit samples: copies them, those of two channels to their own buffers. */
// src: DW4 src/cri/adxspsd.c ADXB_ExecOneSpsd
void ADXB_ExecOneSpsd(AdxbObj *obj) {
    AdxDecPara *buf;
    short *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &obj->dp;
    src = (short *)buf->ibuf;
    if (obj->stat == 1) {
        if (ADXPD_GetStat(obj->xpd) == 0) {
            obj->getwrfunc(obj->getwrobj, &buf->wpos, &buf->nroom, &buf->lp_nsmpl);
            n = buf->pcmbsize - buf->wpos;
            if (buf->nroom < n) {
                n = buf->nroom;
            }
            if (buf->niblk < n) {
                n = buf->niblk;
            }
            dst = buf->pcmbuf + buf->wpos;
            if (obj->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    dst[i] = src[i * 2];
                    dst2[i] = src[i * 2 + 1];
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = src[i];
                }
            }
            obj->stat = 2;
            obj->ndecsmpl = n;
            obj->ndeclen = n * obj->nch * 2;
        }
    }
    if (obj->stat == 2) {
        obj->addwrfunc(obj->addwrobj, obj->ndeclen, obj->ndecsmpl);
        obj->stat = 3;
    }
}

/* 1 when the data starts as an SPSD file does. */
// src: DW4 src/cri/adxspsd.c ADXB_CheckSpsd
int ADXB_CheckSpsd(unsigned char *hdr) {
    return memcmp(hdr, D_0021B838 /* "SPSD" */, 4) == 0;
}
