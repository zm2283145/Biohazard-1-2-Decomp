// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxenc_2.c */
/* CRI ADX encoder (ADXSJE): encoding blocks, the header and the server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#include "cri/string_2.h"
#include "cri/adxenc.h"

#define ADXSJE_PUT(p, size, n)                                    \
    if (adxsje_write68((p), (size), (n), sj) != (n)) {            \
        goto err;                                                 \
    }                                                             \
    len += (size) * (n)

typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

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

extern char *cri_str; /* the copyright text at the end of the header */

int abs(int value);
void adxsje_set_rsig(AdxEnc *e, int ch);
int adxsje_write68(void *src, int size, int n, SfdSj *sj);
short iirflt_put_sig(IirFilt *state, short input);
void iirflt_set_delay(IirFilt *p, short h0, short h1);
void pflt_calc_gain(PredictFilt *f);
short pflt_get_rsig(PredictFilt *f, int i);
void pflt_set_delay(PredictFilt *f, short h0, short h1);
void pflt_set_rsig_q(PredictFilt *f, int i, signed char v);
int adxsje_output_header(AdxEnc *e, SfdSj *sj);
void pflt_calc_coef(PredictFilt *f, int cof, int sfreq);
int adxsje_write_end_code(AdxEnc *e);

#ifdef VERSION_F2
extern char f2_D_00223688[];
#endif

#ifdef VERSION_F2
char *cri_str = f2_D_00223688;
#else
char D_0021CA88[8] = "(c)CRI";

char *cri_str = (char *)D_0021CA88;
#endif

/* The last two decoded samples, the newest first. */
// src: DW4 src/cri/adxenc.c iirflt_get_delay
void iirflt_get_delay(IirFilt *p, unsigned short *h0, unsigned short *h1) {
    unsigned short t = p->d0;
    *h0 = t;
    *h1 = p->d1;
}

/* Takes sample i of a block: stores its residual, what the prediction from the last two samples leaves, and keeps
   the largest one. Sample 0 clears the block first. */
// src: DW4 src/cri/adxenc.c pflt_put_sig
void pflt_put_sig(PredictFilt *f, int i, short input) {
    int j;
    int value;
    short output;
    int level;
    unsigned short prev;

    if (i == 0) {
        for (j = 0; j < f->nsmpl; j++) {
            f->rsig[j] = 0;
        }
        f->max = 0;
    }
    if (f != 0) {
        value = input - ((f->k0 * f->d0) >> 12) - ((f->k1 * f->d1) >> 12);
        f->rsig[i] = output = value > 32767 ? 32767 : (value < -32768 ? -32768 : value);
        level = abs(output);
        if (f->max < level) {
            f->max = level;
        }
        prev = f->d0;
        f->d0 = input;
        f->d1 = prev;
    }
}

/* Takes n samples of every channel from the inputs, in as many pieces as they come. Returns how many, 0 when a
   channel has fewer than n. */
// src: DW4 src/cri/adxenc.c adxsje_get_pcm_data
int adxsje_get_pcm_data(AdxEnc *x, int pos, int n, short **bufs) {
    SfdSjChunk ck;
    int i;
    int cnt;
    SfdSj **sj;

    sj = x->sji;
    cnt = 0;
    for (i = 0; i < x->nch; i++) {
        cnt = sj[i]->vtbl->getNumData(sj[i], 1) / sizeof(short);
        if (cnt < n) {
            return 0;
        }
    }
    for (i = 0; i < x->nch; i++) {
        for (cnt = 0; cnt < n;) {
            sj[i]->vtbl->getChunk(sj[i], 1, n * 2, &ck);
            memcpy(&bufs[i][cnt], ck.data, ck.len);
            cnt += (short)(ck.len / sizeof(short));
            sj[i]->vtbl->putChunk(sj[i], 0, &ck);
        }
    }
    return cnt;
}

/* Runs channel ch's block through the prediction filter twice: first on the true samples, to find the gain, then
   with the history the decoder will have, so that the errors of rounding to 4 bits do not build up. */
// src: DW4 src/cri/adxenc.c adxsje_calc_rsig
int adxsje_calc_rsig(AdxEnc *e, int ch) {
    PredictFilt *f;
    IirFilt *pred;
    unsigned short h0;
    unsigned short h1;
    short sample;
    short decoded;
    int level;
    int i;

    f = e->pflt[ch];
    pred = f->iflt;
    pflt_set_delay(f, e->preblk_d0[ch], e->preblk_d1[ch]);
    /* match: *(e->osig[ch] + i) keeps the row's offset as a loop value of its own; e->osig[ch][i] does not. */
    for (i = 0; i < e->nsmpl_blk; i++) {
        pflt_put_sig(f, i, *(e->osig[ch] + i));
    }
    pflt_calc_gain(f);
    iirflt_set_delay(f->iflt, e->preblk_d0[ch], e->preblk_d1[ch]);
    for (i = 0; i < e->nsmpl_blk; i++) {
        sample = *(e->osig[ch] + i);
        iirflt_get_delay(pred, &h0, &h1);
        pflt_set_delay(f, h0, h1);
        pflt_put_sig(f, i, sample);
        level = pflt_get_rsig(f, i) * f->dgain;
        level = (short)(level > 32767 ? 32767 : (level < -32768 ? -32768 : level));
        level = (level < 0 ? level - 2340 : level + 2340) / 4681;
        level = level >= 7 ? 7 : (level < -8 ? -8 : level);
        pflt_set_rsig_q(f, i, level);
        level *= f->gain;
        decoded = level > 32767 ? 32767 : (level < -32768 ? -32768 : level);
        iirflt_put_sig(f->iflt, decoded);
    }
    return 0;
}

/* Encodes the next block of every channel, with silence after the last sample. Returns its length in samples, 0 when
   the inputs hold too little. */
// src: DW4 src/cri/adxenc.c adxsje_encode_blk
int adxsje_encode_blk(AdxEnc *e) {
    short *bufs[2];
    unsigned short h0;
    unsigned short h1;
    int n;
    int i;
    int ch;
    PredictFilt *f;
    IirFilt *pred;

    bufs[0] = e->osig[0];
    bufs[1] = e->osig[1];
    n = e->total_nsmpl - e->encpos;
    if (e->nsmpl_blk < n) {
        n = e->nsmpl_blk;
    }
    if (adxsje_get_pcm_data(e, e->encpos, n, bufs) == 0) {
        return 0;
    }
    if (n < e->nsmpl_blk) {
        for (i = 0; i < e->nch; i++) {
            if (bufs[i] != 0) {
                memset(bufs[i] + n, 0, (e->nsmpl_blk - n) * 2);
            }
        }
    }
    e->encpos += e->nsmpl_blk;
    for (ch = 0; ch < e->nch; ch++) {
        adxsje_calc_rsig(e, ch);
        f = e->pflt[ch];
        pred = f->iflt;
        e->gain[ch] = f->gain;
        e->dgain[ch] = f->dgain;
        iirflt_get_delay(pred, &h0, &h1);
        e->preblk_d0[ch] = h0;
        e->preblk_d1[ch] = h1;
        adxsje_set_rsig(e, ch);
    }
    return e->nsmpl_blk;
}

/* Writes the encoded block of every channel: 2 bytes of gain, mixed with the key, and 16 bytes of samples. A silent
   block has 0 for the gain. Returns the bytes written. */
// src: DW4 src/cri/adxenc.c adxsje_output_sdata
int adxsje_output_sdata(AdxEnc *e) {
    int *blk;
    SfdSj *sj;
    short s;
    char b;
    int total;
    int i;

    total = 0;
    sj = e->sjo;
    for (i = 0; i < e->nch; i++) {
        s = e->key ^ (e->gain[i] - 1);
        blk = e->sdata[i];
        e->key = (e->key * e->km + e->ka) & 0x7fff;
        if (blk[0] == 0 && blk[1] == 0 && blk[2] == 0 && blk[3] == 0) {
            s = 0;
        }
        b = s >> 8;
        adxsje_write68(&b, 1, 1, sj);
        b = s;
        adxsje_write68(&b, 1, 1, sj);
        adxsje_write68(blk, 1, 16, sj);
        total += 18;
    }
    return total;
}

/* Encodes blocks while the output has room and samples are left; returns the bytes written. */
// src: DW4 src/cri/adxenc.c adxsje_encode_data
int adxsje_encode_data(AdxEnc *e) {
    SfdSj *sj;
    int total;

    total = 0;
    sj = e->sjo;
    do {
        if (sj->vtbl->getNumData(sj, 0) / 18 / e->nch <= 0) {
            break;
        }
        if (adxsje_encode_blk(e) == 0) {
            break;
        }
        total += adxsje_output_sdata(e);
    } while (e->encpos < e->total_nsmpl);
    return total;
}

/* Gets ready once every input has its first sample: that sample is the history to start from. Writes the header,
   sets the filters and goes on to encoding. */
// src: DW4 src/cri/adxenc.c adxsje_encode_prep
void adxsje_encode_prep(AdxEnc *e) {
    SfdSjChunk ck;
    SfdSj *out;
    int i;
    int n;

    out = e->sjo;
    for (i = 0; i < e->nch; i++) {
        e->sji[i]->vtbl->getChunk(e->sji[i], 1, 2, &ck);
        if (ck.len == 0) {
            break;
        }
        e->idly0[i] = e->idly1[i] = *(short *)ck.data;
        e->sji[i]->vtbl->ungetChunk(e->sji[i], 1, &ck);
    }
    if (i < e->nch) {
        return;
    }
    for (i = 0; i < e->nch; i++) {
        e->preblk_d0[i] = e->idly0[i];
        e->preblk_d1[i] = e->idly1[i];
    }
    n = adxsje_output_header(e, out);
    if (n == 0) {
        return;
    }
    e->total_encdtlen += n;
    for (i = 0; i < e->nch; i++) {
        pflt_calc_coef(e->pflt[i], e->cof, e->sfreq);
    }
    e->stat = 2;
}

/* Encodes what the inputs and the output allow, and writes the end code after the last sample. */
// src: DW4 src/cri/adxenc.c adxsje_encode_exec
void adxsje_encode_exec(AdxEnc *e) {
    int count;

    /* match: the game tests endflag again after setting it; loops without goto put the blocks in another order. */
loop:
    if (e->endflag == 0) {
        while ((count = adxsje_encode_data(e)) != 0) {
            e->total_encdtlen += count;
            if (e->encpos >= e->total_nsmpl) {
                e->endflag = 1;
                goto loop;
            }
        }
        return;
    }
    if (adxsje_write_end_code(e) > 0) {
        e->stat = 3;
    }
}

/* One server step of an encoder. */
// src: DW4 src/cri/adxenc.c ADXSJE_ExecHndl
void ADXSJE_ExecHndl(AdxEnc *e) {
    if (e->stat == 1) {
        adxsje_encode_prep(e);
    } else if (e->stat == 2) {
        adxsje_encode_exec(e);
    }
}

/* Writes n items of size 1, 2 or 4 bytes to the output stream, the 2- and 4-byte ones byte-swapped (big-endian ADX
   files). Returns n, or 0 when the stream has no room. */
/* match: stands before adxsje_output_header, whose branches get other delay slots when it comes later. */
// src: DW4 src/cri/adxenc.c adxsje_write68
int adxsje_write68(void *src, int size, int n, SfdSj *sj) {
    SfdSjChunk ck;
    int nbyte;
    int i;
    int *s4;
    int *d4;
    short *s2;
    short *d2;
    int w;

    nbyte = size * n;
    sj->vtbl->getChunk(sj, 0, nbyte, &ck);
    if (ck.len < nbyte) {
        sj->vtbl->ungetChunk(sj, 0, &ck);
        return 0;
    }
    if (size == 4) {
        s4 = src;
        d4 = (int *)ck.data;
        for (i = 0; i < n; i++) {
            w = *s4++;
            *d4++ = ((w >> 24) & 0xff) | ((w >> 8) & 0xff00) | ((w << 8) & 0xff0000) | (w << 24);
        }
    } else if (size == 2) {
        s2 = src;
        d2 = (short *)ck.data;
        for (i = 0; i < n; i++) {
            *d2++ = ((*s2 >> 8) & 0xff) | ((*s2 << 8) & 0xff00);
            s2++;
        }
    } else if (size == 1) {
        memcpy(ck.data, src, (unsigned short)n);
    } else {
        for (;;) {
        }
    }
    sj->vtbl->putChunk(sj, 1, &ck);
    return n;
}

/* Writes the ADX header: the fixed part, the loop records, the AINF chunk (Outbreak has no CINF chunk), zeros and the
   copyright text. Returns its size, or 0 when the output stream has no room or a write falls short. */
// src: DW4 src/cri/adxenc.c adxsje_output_header
int adxsje_output_header(AdxEnc *e, SfdSj *sj) {
    SfdSjChunk ck;
    int i4;
    unsigned short tag;
    short hdr;
    short i2;
    signed char i1;
    int padlen;
    int crilen;
    int room;
    int len;
    int i;

    crilen = strlen(cri_str);
    sj->vtbl->getChunk(sj, 0, 0x7fffffff, &ck);
    room = ck.len;
    sj->vtbl->ungetChunk(sj, 0, &ck);
    if (room < e->hdinfo_size + 4) {
        return 0;
    }
    tag = 0x8000;
    if (adxsje_write68(&tag, 2, 1, sj) != 1) {
        goto err;
    }
    hdr = e->hdinfo_size;
    if (adxsje_write68(&hdr, 2, 1, sj) != 1) {
        goto err;
    }
    len = 0;
    i1 = e->code;
    ADXSJE_PUT(&i1, 1, 1);
    i1 = e->blklen;
    ADXSJE_PUT(&i1, 1, 1);
    i1 = e->bps;
    ADXSJE_PUT(&i1, 1, 1);
    i1 = e->nch;
    ADXSJE_PUT(&i1, 1, 1);
    i4 = e->sfreq;
    ADXSJE_PUT(&i4, 4, 1);
    i4 = e->encd_nsmpl;
    ADXSJE_PUT(&i4, 4, 1);
    i2 = e->cof;
    ADXSJE_PUT(&i2, 2, 1);
    i1 = 4;
    ADXSJE_PUT(&i1, 1, 1);
    if ((short)e->key == 0) { /* match: the game reads the key signed here */
        i1 = 0;
    } else {
        i1 = 8;
    }
    ADXSJE_PUT(&i1, 1, 1);
    i4 = 0;
    ADXSJE_PUT(&i4, 4, 1);
    i2 = e->idly0[0];
    ADXSJE_PUT(&i2, 2, 1);
    i2 = e->idly1[0];
    ADXSJE_PUT(&i2, 2, 1);
    i2 = e->idly0[1];
    ADXSJE_PUT(&i2, 2, 1);
    i2 = e->idly1[1];
    ADXSJE_PUT(&i2, 2, 1);
    if (e->nloop > 0) {
        i2 = e->ins_nsmpl;
        ADXSJE_PUT(&i2, 2, 1);
        i2 = e->nloop;
        ADXSJE_PUT(&i2, 2, 1);
        for (i = 0; i < e->nloop; i++) {
            i2 = i;
            ADXSJE_PUT(&i2, 2, 1);
            i2 = 1;
            ADXSJE_PUT(&i2, 2, 1);
            i4 = e->lp_spos;
            ADXSJE_PUT(&i4, 4, 1);
            i4 = e->lp_sofst;
            ADXSJE_PUT(&i4, 4, 1);
            i4 = e->lp_epos;
            ADXSJE_PUT(&i4, 4, 1);
            i4 = e->lp_eofst;
            ADXSJE_PUT(&i4, 4, 1);
        }
    }
    if (e->ainf_flg == 1) {
        if (e->nloop == 0) {
            i4 = 0;
            ADXSJE_PUT(&i4, 4, 1);
        }
        i4 = 0x41494e46;  /* "AINF" */
        ADXSJE_PUT(&i4, 4, 1);
        i4 = 24;
        ADXSJE_PUT(&i4, 4, 1);
        ADXSJE_PUT(e->dataid, 1, 16);
        i2 = e->outvol;
        ADXSJE_PUT(&i2, 2, 1);
        i2 = 0;
        ADXSJE_PUT(&i2, 2, 1);
        i2 = e->outpan[0];
        ADXSJE_PUT(&i2, 2, 1);
        i2 = e->outpan[1];
        ADXSJE_PUT(&i2, 2, 1);
    }
    i1 = 0;
    padlen = e->hdinfo_size - crilen;
    while (len < padlen) {
        ADXSJE_PUT(&i1, 1, 1);
    }
    ADXSJE_PUT(cri_str, 1, crilen);
    return len + 4;
err:
    return 0;
}
