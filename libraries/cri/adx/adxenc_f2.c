// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxenc_f2.c */
/* CRI ADX encoder: starting, ending and running the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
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

};

extern AdxEnc adxsje_obj[8];

int ADXKEY_Init(void);
int ADXKEY_Finish(void);

/* Starts the key part and clears the eight encoders. */
// src: DW4 src/cri/adxenc.c ADXSJE_Init
void ADXSJE_Init(void) {
    ADXKEY_Init();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

/* Ends the key part and clears the eight encoders. */
// src: DW4 src/cri/adxenc.c ADXSJE_Finish
void ADXSJE_Finish(void) {
    ADXKEY_Finish();
    memset(adxsje_obj, 0, sizeof(adxsje_obj));
}

/* Runs one step of every encoder in use. */
// src: DW4 src/cri/adxenc.c ADXSJE_ExecServer
void ADXSJE_ExecServer(void) {
    int i;
    AdxEnc *e;

    e = adxsje_obj;
    i = 7;
    do {
        if (e->used == 1) {
            ADXSJE_ExecHndl(e);
        }
        i -= 1;
        e++;
    } while (i >= 0);
}
