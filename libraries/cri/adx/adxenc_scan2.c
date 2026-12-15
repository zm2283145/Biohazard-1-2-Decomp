// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_scan2.c */
/* CRI ADX encoder (ADXSJE): packing a block of 4-bit samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#ifndef VERSION_F2    /* File 2 lists pflt_get_rsig itself */
#define pflt_get_rsig func_0012E290
#endif
#include "cri/adxenc.h"

typedef struct IirFilt IirFilt;

typedef struct PredictFilt {
    char used;                  /* 0x00 */
    char rsv1;                  /* 0x01 */
    short rsv2;                 /* 0x02 */
    short k0;                   /* 0x04 */
    short k1;                   /* 0x06 */
    short d0;                   /* 0x08 */
    short d1;                   /* 0x0a */
    short d0_0;                 /* 0x0c */
    short d1_0;                 /* 0x0e */
    short d0_1;                 /* 0x10 */
    short d1_1;                 /* 0x12 */
    int nsmpl;                  /* 0x14 */
    short rsig[32];             /* 0x18 */
    signed char rsig_q[32];     /* 0x58 */
    int max;                    /* 0x78 */
    short gain;                 /* 0x7c */
    char pad126[2];
    double dgain;               /* 0x80 */
    IirFilt *iflt;              /* 0x88 */
    char pad140[4];
} PredictFilt;

/* An encoder, as far as Outbreak's goes (DW4's has three more members for a comment block). */
struct AdxEnc {
    signed char used;       /* 0x00 */
    signed char stat;       /* 0x01 */
    signed char maxnch;     /* 0x02 */
    signed char endflag;    /* 0x03 */
    SfdSj *sji[2];          /* 0x04 */
    SfdSj *sjo;             /* 0x0C */
    SfdSjChunk cki[2];      /* 0x10 */
    SfdSjChunk cko;         /* 0x20 */
    int total_encsmpl;      /* 0x28 */
    int total_encdtlen;     /* 0x2C */
    int encpos;             /* 0x30 */
    int maxencsmpl;         /* 0x34 */
    int org_nsmpl;          /* 0x38 */
    int total_nsmpl;        /* 0x3C */
    int strm_nsmpl;         /* 0x40 */
    int nsmpl_blk;          /* 0x44 */
    int hdinfo_size;        /* 0x48 */
    int code;               /* 0x4C */
    int blklen;             /* 0x50 */
    int bps;                /* 0x54 */
    int nch;                /* 0x58 */
    int sfreq;              /* 0x5C */
    int encd_nsmpl;         /* 0x60 */
    int cof;                /* 0x64 */
    int ins_nsmpl;          /* 0x68 */
    int nloop;              /* 0x6C */
    int lp_spos;            /* 0x70 */
    int lp_sofst;           /* 0x74 */
    int lp_epos;            /* 0x78 */
    int lp_eofst;           /* 0x7C */
    PredictFilt *pflt[2];   /* 0x80 */
    short preblk_d0[2];     /* 0x88 */
    short preblk_d1[2];     /* 0x8C */
    short osig[2][32];      /* 0x90 */
    short rsig[2][32];      /* 0x110 */
    short rsig_g[2][32];    /* 0x190 */
    short rsig_q[2][32];    /* 0x210 */
    short gain[2];          /* 0x290 */
    char pad294[4];
    double dgain[2];        /* 0x298 */
    int sdata[2][4];        /* 0x2A8 */
    short idly0[2];         /* 0x2C8 */
    short idly1[2];         /* 0x2CC */
    unsigned short key;     /* 0x2D0 */
    unsigned short km;      /* 0x2D2 */
    unsigned short ka;      /* 0x2D4 */
    signed char ainf_flg;   /* 0x2D6 */
    char dataid[16];        /* 0x2D7 */
    char pad2E7;
    short outvol;           /* 0x2E8 */
    short outpan[2];        /* 0x2EA */
}; /* size 0x2F0 */

short pflt_get_rsig(PredictFilt *f, int i);

/* Quantizes channel ch's block: the filter residuals, scaled to 16 bits, become 4-bit nibbles (4681 = 32768 / 7 per
   step, rounded half away from zero) packed big-end first into e->sdata[ch]; recon gets the dequantized samples. */
// src: DW4 src/cri/adxenc.c adxsje_set_rsig
void adxsje_set_rsig(AdxEnc *e, int ch) {
    int j = 0;
    PredictFilt *f;
    short *resid;
    short *norm;
    short *recon;
    unsigned char *data;
    int per;
    int byte;
    int level;
    int i;
    int nib;

    resid = e->rsig[ch];
    norm = e->rsig_g[ch];
    recon = e->rsig_q[ch];
    data = (unsigned char *)e->sdata[ch];
    per = 8 / e->bps;
    f = e->pflt[ch];
    byte = -1;
    for (i = 0; i < e->nsmpl_blk; i++) {
        resid[i] = pflt_get_rsig(f, i);
        level = resid[i] * f->dgain;
        level = (level > 32767) ? 32767 : ((level < -32768) ? -32768 : level);
        norm[i] = level;
        if (norm[i] < 0) {
            level = (level - 2340) / 4681;
        } else {
            level = (level + 2340) / 4681;
        }
        nib = level >= 7 ? 7 : (level < -8 ? -8 : level);
        level = nib * f->gain * f->dgain;
        level = (level > 32767) ? 32767 : ((level < -32768) ? -32768 : level);
        recon[i] = level;
        if (i % per == 0) {
            byte++;
            data[byte] = 0;
            j = 1;
        }
        nib = ((nib << (8 - e->bps)) & 0xff) >> (8 - e->bps);
        data[byte] |= nib << ((per - j) * e->bps);
        j++;
    }
}
