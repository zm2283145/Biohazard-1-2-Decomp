// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxaiff.c */
/* CRI ADX decoder: AIFF files, their header and their 16-bit samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxaiff.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

#define BSWAP16(x) (((x) >> 8) | (((x) << 8) & 0xFF00))
#define GET16(p) ((p)[0] | ((p)[1] << 8))
#define GET32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define SWAP32(x) ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))
/* match: for the lengths the top byte is shifted unsigned; with SWAP32 registers differ. */
#define SWAP32_LEN(x) \
    ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((unsigned int)(x) << 24))

enum AiffChunk {
    AIFF_FORM = 0x4D524F46,
    AIFF_AIFF = 0x46464941,
    AIFF_COMM = 0x4D4D4F43,
    AIFF_SSND = 0x444E5353
};

extern char AIFF[];

char FORM[16] =
    "FORM\0\0\0\0"
    "AIFF";

/* Walks the chunks: COMM gives the channel count, sample count, bit depth and the 80-bit sample rate, SSND the
   start of the samples, which is returned (0 when the file is no AIFF). */
// src: DW4 src/cri/adxaiff.c AIFF_GetInfo
unsigned char *AIFF_GetInfo(unsigned char *buf, int *sfreq, int *nch, int *bits, int *nsmpl) {
    unsigned char *p;
    unsigned char *end;
    unsigned char *data;
    unsigned int id;
    int size;
    int word;
    unsigned short w16;
    unsigned int ofs;
    unsigned short exp;
    unsigned short mant;
    int nsmp;
    int have_ssnd;
    int have_comm;

    p = buf;
    id = GET32(p);
    p += 4;
    size = GET32(p);
    size = SWAP32_LEN(size);
    p += 4;
    word = GET32(p);
    p += 4;
    data = 0;
    have_ssnd = 0;
    have_comm = 0;
    if (id != AIFF_FORM) {
        return 0;
    }
    if (word != AIFF_AIFF) {
        return 0;
    }
    end = p + size - 4;
    while (p < end) {
        id = GET32(p);
        p += 4;
        size = GET32(p);
        size = SWAP32_LEN(size);
        p += 4;
        switch (id) {
        case AIFF_COMM:
            if (!have_comm) {
                if (size < 18) {
                    return 0;
                }
                have_comm = 1;
                w16 = GET16(p);
                p += 2;
                *nch = BSWAP16(w16);
                nsmp = GET32(p);
                p += 4;
                *nsmpl = SWAP32(nsmp);
                w16 = GET16(p);
                p += 2;
                *bits = BSWAP16(w16);
                exp = GET16(p);
                p += 2;
                mant = GET16(p);
                p += 8;
                *sfreq = (unsigned short)BSWAP16(mant) >> (0x400E - (unsigned short)BSWAP16(exp));
                if (have_ssnd) {
                    return data;
                }
            }
            break;
        case AIFF_SSND:
            /* @bug: a chunk that comes before COMM is not stepped over, so the walk goes on inside the samples. */
            if (!have_ssnd) {
                have_ssnd = 1;
                ofs = GET32(p);
                p += 4;
                ofs = SWAP32_LEN(ofs);
                data = p + ofs;
                if (have_comm) {
                    return data;
                }
            }
            break;
        default:
            p += (size + 1) & ~1;
            break;
        }
    }
    return data;
}

/* 1 when the data starts as an AIFF file does. */
// src: DW4 src/cri/adxaiff.c ADXB_CheckAiff
int ADXB_CheckAiff(unsigned char *hdr) {
    if (memcmp(hdr, FORM, 4) == 0 && memcmp(hdr + 8, AIFF, 4) == 0) {
        return 1;
    }
    return 0;
}

/* The header's values in ADX_DecodeInfo's form. Needs at least 4096 bytes; returns -1 when they hold no AIFF header. */
// src: DW4 src/cri/adxaiff.c ADX_DecodeInfoAiff
int ADX_DecodeInfoAiff(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                       signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl) {
    int freq;
    int ch;
    int bits;
    int smpl;
    unsigned char *data;

    if (len < 4096) {
        *hdrlen = 0;
        return -1;
    }
    data = AIFF_GetInfo(buf, &freq, &ch, &bits, &smpl);
    if (data == 0) {
        return -1;
    }
    *hdrlen = data - buf;
    if (*hdrlen <= 0) {
        return -1;
    }
    *sfreq = freq;
    *nch = ch;
    *fmtbps = bits;
    *nsmpl = smpl;
    *hdrtype = -1;
    *blklen = *nch * *fmtbps / 8;
    *blksmpl = 1;
    return 0;
}

/* One decode step of 16-bit samples: swaps their bytes from big-endian and spreads two channels to their buffers. */
// src: DW4 src/cri/adxaiff.c ADXB_ExecOneAiff16
void ADXB_ExecOneAiff16(AdxbObj *adxb) {
    AdxDecPara *buf;
    unsigned short *src;
    short *dst;
    short *dst2;
    unsigned int sample;
    int n;
    int i;

    buf = &adxb->dp;
    src = (unsigned short *)buf->ibuf;
    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &buf->wpos, &buf->nroom, &buf->lp_nsmpl);
            n = buf->pcmbsize - buf->wpos;
            if (buf->nroom < n) {
                n = buf->nroom;
            }
            if (buf->niblk < n) {
                n = buf->niblk;
            }
            dst = buf->pcmbuf + buf->wpos;
            if (adxb->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    sample = src[i * 2];
                    dst[i] = (sample >> 8) | (sample << 8);
                    sample = src[i * 2 + 1];
                    dst2[i] = (sample >> 8) | (sample << 8);
                }
            } else {
                for (i = 0; i < n; i++) {
                    sample = src[i];
                    dst[i] = (sample >> 8) | (sample << 8);
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = n;
            adxb->ndeclen = n * adxb->nch * 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}
