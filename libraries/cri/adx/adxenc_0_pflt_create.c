// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_create.c */
/* CRI ADX encoder: taking a prediction filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */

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

extern PredictFilt adxsje_prdflt_obj[16];

IirFilt *iirflt_create(void);

/* Takes a prediction filter for blocks of nsmpl samples, with a decoding filter. 0 when none is free. */
// src: DW4 src/cri/adxenc.c pflt_create
PredictFilt *pflt_create(int nsmpl) {
    IirFilt *pred = iirflt_create();
    PredictFilt *entry;
    int i;

    if (pred == 0) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        entry = &adxsje_prdflt_obj[i];
        if (entry->used == 0) {
            break;
        }
    }
    /* @bug: with no free entry, these go into the last one, which is in use. */
    entry->nsmpl = nsmpl;
    entry->iflt = pred;
    if (i < 16) {
        entry->used = 1;
        return entry;
    }
    return 0;
}
