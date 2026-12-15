// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_Start.c */
/* CRI ADX encoder (ADXSJE): starting to encode.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#include "cri/string_2.h"
#include "cri/adxenc.h"

typedef struct PredictFilt PredictFilt;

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

/* Puts the silent samples that go before the sound into every input, clears the counts and starts. Stops for good
   when an input has no room for them. */
// src: DW4 src/cri/adxenc.c ADXSJE_Start
void ADXSJE_Start(AdxEnc *x) {
    SfdSjChunk ck;
    int i;
    int len;

    for (i = 0; i < x->nch; i++) {
        len = x->ins_nsmpl * 2;
        if (len > 0) {
            x->sji[i]->vtbl->getChunk(x->sji[i], 0, len, &ck);
            if (ck.len != len) {
                x->sji[i]->vtbl->ungetChunk(x->sji[i], 0, &ck);
                for (;;) {
                }
            }
            memset(ck.data, 0, ck.len);
            x->sji[i]->vtbl->putChunk(x->sji[i], 1, &ck);
        }
    }
    x->total_encsmpl = 0;
    x->total_encdtlen = 0;
    x->encpos = 0;
    x->endflag = 0;
    x->stat = 1;
}
