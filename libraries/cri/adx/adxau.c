// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxau.c */
/* CRI ADX decoder: AU files, their header and their samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxau.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

#define GET32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define SWAP32(x) ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))

/* AdxbObj.cdctype of an AU file */
enum AdxbAuFmt {
    ADXB_AU_PCM_16 = 0,
    ADXB_AU_PCM_8 = 1,
    ADXB_AU_ULAW = 2
};

/* The encoding word of the AU header. */
enum AuEncoding {
    AU_ENC_ULAW_8 = 1,
    AU_ENC_LINEAR_8 = 2,
    AU_ENC_LINEAR_16 = 3
};

extern short adxb_ulaw_tbl[256];
extern char D_0021AFA0[];
extern char D_0021AFA8[];

void ADXB_ExecOneAu8(AdxbObj *adxb);

/* Reads the big-endian header words, sets the sample format and returns the start of the sample data. */
// src: DW4 src/cri/adxau.c AU_GetInfo
unsigned char *AU_GetInfo(unsigned char *buf, int len, int *sfreq, int *nch, int *bits, int *nsmpl,
                          int *fmt) {
    unsigned char *p;
    unsigned int magic;
    unsigned int ofst;
    unsigned int size;
    unsigned int enc;
    int word;
    int ch;

    p = buf;
    magic = GET32(p);
    p += 4;
    if (magic != 0x0064732E && magic != 0x646E732E) {
        return 0;
    }
    ofst = GET32(p);
    ofst = SWAP32(ofst);
    p += 4;
    if (len < (int)ofst) {
        return 0;
    }
    size = GET32(p);
    size = SWAP32(size);
    p += 4;
    enc = GET32(p);
    enc = SWAP32(enc);
    p += 4;
    switch (enc) {
    case AU_ENC_ULAW_8:
        *fmt = ADXB_AU_ULAW;
        *bits = 8;
        break;
    case AU_ENC_LINEAR_8:
        *fmt = ADXB_AU_PCM_8;
        *bits = 8;
        break;
    case AU_ENC_LINEAR_16:
        *fmt = ADXB_AU_PCM_16;
        *bits = 16;
        break;
    default:
        return 0;
    }
    *sfreq = GET32(p);
    p += 4;
    *sfreq = SWAP32(*sfreq);
    word = GET32(p);
    p += 4;
    ch = SWAP32(word);
    *nch = ch;
    if (*fmt == ADXB_AU_ULAW) {
        *nsmpl = (int)size / ch;
    } else if (*fmt == ADXB_AU_PCM_8) {
        *nsmpl = (int)size / ch;
    } else if (*fmt == ADXB_AU_PCM_16) {
        *nsmpl = (int)size / 2 / ch;
    } else {
        *nsmpl = 0x7FFF0000;
    }
    return buf + ofst;
}

/* 1 when the data starts as an AU file does. */
// src: DW4 src/cri/adxau.c ADXB_CheckAu
int ADXB_CheckAu(unsigned char *hdr) {
    if (memcmp(hdr, D_0021AFA0 /* ".snd" */, 4) == 0 || memcmp(hdr, D_0021AFA8 /* ".sd" */, 4) == 0) {
        return 1;
    }
    return 0;
}

/* The header's values in ADX_DecodeInfo's form, plus the sample format; -1 when the data holds no AU header. */
// src: DW4 src/cri/adxau.c ADX_DecodeInfoAu
int ADX_DecodeInfoAu(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                     signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, int *fmt) {
    int freq;
    int ch;
    int bits;
    int smpl;
    unsigned char *data;

    if (len < 8) {
        *hdrlen = 0;
        return -1;
    }
    data = AU_GetInfo(buf, len, &freq, &ch, &bits, &smpl, fmt);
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

/* One decode step of 16-bit samples: swaps their bytes from big-endian. Samples of two channels go to their own
   buffers. */
// src: DW4 src/cri/adxau.c ADXB_ExecOneAu16
void ADXB_ExecOneAu16(AdxbObj *adxb) {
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

/* One decode step of 8-bit AIFF samples; the same code as ADXB_ExecOneAu8 (adxau_1.c), the name in DW4's file. */
// src: DW4 src/cri/adxau.c ADXB_ExecOneAu8
void ADXB_ExecOneAiff8(AdxbObj *adxb) {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &adxb->dp;
    src = (unsigned char *)buf->ibuf;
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
                    dst[i] = src[i * 2] << 8;
                    dst2[i] = src[i * 2 + 1] << 8;
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = src[i] << 8;
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = n;
            adxb->ndeclen = n * adxb->nch;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

/* One decode step of mu-law samples: each byte is looked up as a 16-bit sample. */
// src: DW4 src/cri/adxau.c ADXB_ExecOneAuUlaw
void ADXB_ExecOneAuUlaw(AdxbObj *adxb) {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &adxb->dp;
    src = (unsigned char *)buf->ibuf;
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
                    dst[i] = adxb_ulaw_tbl[src[i * 2]];
                    dst2[i] = adxb_ulaw_tbl[src[i * 2 + 1]];
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = adxb_ulaw_tbl[src[i]];
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = n;
            adxb->ndeclen = n * adxb->nch;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

/* One decode step, by the sample format. */
void ADXB_ExecOneAu(AdxbObj *adxb) {
    if (adxb->cdctype == ADXB_AU_ULAW) {
        ADXB_ExecOneAuUlaw(adxb);
    } else if (adxb->cdctype == ADXB_AU_PCM_8) {
        ADXB_ExecOneAu8(adxb);
    } else {
        ADXB_ExecOneAu16(adxb);
    }
}
