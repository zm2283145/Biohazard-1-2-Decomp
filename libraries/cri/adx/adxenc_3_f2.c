// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxenc_3_f2.c */
/* CRI ADX encoder: its filter entries and the key text. */
#include "cri/string_2.h"
#include "cri/adxenc.h"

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

struct AdxEnc {
    signed char used;
    signed char stat;
    signed char maxnch;
    signed char endflag;
    SfdSj *sji[2];
    SfdSj *sjo;
    SfdSjChunk cki[2];
    SfdSjChunk cko;
    int total_encsmpl;
    int total_encdtlen;
    int encpos;
    int maxencsmpl;
    int org_nsmpl;
    int total_nsmpl;
    int strm_nsmpl;
    int nsmpl_blk;
    int hdinfo_size;
    int code;
    int blklen;
    int bps;
    int nch;
    int sfreq;
    int encd_nsmpl;
    int cof;
    int ins_nsmpl;
    int nloop;
    int lp_spos;
    int lp_sofst;
    int lp_epos;
    int lp_eofst;
    PredictFilt *pflt[2];
    short preblk_d0[2];
    short preblk_d1[2];
    short osig[2][32];
    short rsig[2][32];
    short rsig_g[2][32];
    short rsig_q[2][32];
    short gain[2];
    char pad660[4];
    double dgain[2];
    int sdata[2][4];
    short idly0[2];
    short idly1[2];
    unsigned short key;
    unsigned short km;
    unsigned short ka;
    signed char ainf_flg;
    char dataid[16];
    char pad743;
    short outvol;
    short outpan[2];
    signed char cinf_flg;
    char pad751;
    void *cinf;
    int cinf_len;
};

extern IirFilt adxsje_iirflt_obj[16];

int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);

/* Clears the 16 filter entries. */
// src: DW4 src/cri/adxenc.c iirflt_init
void iirflt_init(void) {
    memset(adxsje_iirflt_obj, 0, sizeof(adxsje_iirflt_obj));
}

/* Frees a filter entry. */
// src: DW4 src/cri/adxenc.c iirflt_destroy
void iirflt_destroy(IirFilt *entry) {
    if (entry != 0) {
        entry->used = 0;
        memset(entry, 0, sizeof(IirFilt));
    }
}

/* Sets the encoder's key: ADXKEY_GenerateKey turns the text into the three key values. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetExtString
void ADXSJE_SetExtString(AdxEnc *e, const char *text) {
    unsigned short a, b, c;

    ADXKEY_GenerateKey(text, strlen(text), &a, &b, &c);
    e->key = a;
    e->km = b;
    e->ka = c;
}
