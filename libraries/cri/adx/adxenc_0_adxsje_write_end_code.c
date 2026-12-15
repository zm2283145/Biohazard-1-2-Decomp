// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_adxsje_write_end_code.c */
/* CRI ADX encoder (ADXSJE): the end of the file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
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

int adxsje_write68(void *src, int size, int n, SfdSj *sj);

/* Writes the end code 0x8001, its length and zeros: one block, or with a loop up to a whole 2048-byte sector.
   Returns the bytes written, 0 when the output has no room. */
// src: DW4 src/cri/adxenc.c adxsje_write_end_code
int adxsje_write_end_code(AdxEnc *e) {
    int len;
    unsigned short tag;
    char zero;
    int n;
    int i;
    SfdSj *sj;
    int ofst;

    sj = e->sjo;
    ofst = e->total_encdtlen;
    if (e->nloop <= 0) {
        len = e->blklen;
    } else {
        len = (ofst + e->blklen + 2047) / 2048 * 2048 - ofst;
    }
    n = len - 4;
    if (sj->vtbl->getNumData(sj, 0) < len) {
        return 0;
    }
    tag = 0x8001;
    adxsje_write68(&tag, 2, 1, sj);
    tag = n;
    adxsje_write68(&tag, 2, 1, sj);
    zero = 0;
    for (i = 0; i < n; i++) {
        adxsje_write68(&zero, 1, 1, sj);
    }
    return len;
}
