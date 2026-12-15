// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_pflt_calc_coef.c */
/* CRI ADX encoder: the coefficients of both filters.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#include "cri/adxdcd.h"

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

void iirflt_set_coef(IirFilt *p, short k0, short k1);
void pflt_set_coef(PredictFilt *f, short k0, short k1);

/* Works out the coefficients from the cutoff frequency and the sample rate and gives them to both filters. */
// src: DW4 src/cri/adxenc.c pflt_calc_coef
void pflt_calc_coef(PredictFilt *f, int cof, int sfreq) {
    short k0;
    short k1;

    ADX_GetCoefficient((short)cof, sfreq, &k0, &k1); /* the header has 16 bits for the cutoff */
    pflt_set_coef(f, k0, k1);
    iirflt_set_coef(f->iflt, k0, k1);
}
