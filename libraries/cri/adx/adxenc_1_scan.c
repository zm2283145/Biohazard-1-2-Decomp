// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxenc_1_scan.c */
/* CRI ADX encoder: the gain of a block.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */
#ifndef VERSION_F2    /* File 2 lists AdxGainDataMax itself */
#define AdxGainDataMax D_001FACD8
#endif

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

extern int AdxGainDataMax;

#ifdef VERSION_F2
char f2_D_00223688[8] = "(c)CRI";
#endif

#ifdef VERSION_F2
int AdxGainDataMax = 4096;
#endif

/* The gain that fits the block's largest residual into 3 bits and a sign, from 1 to AdxGainDataMax, and the factor
   that scales that residual to 32767. */
// src: DW4 src/cri/adxenc.c pflt_calc_gain
void pflt_calc_gain(PredictFilt *f) {
    int scale;
    int n;

    n = (f->max - 1) / 7 + 1;
    scale = (n < AdxGainDataMax) ? n : AdxGainDataMax;
    scale = (scale < 1) ? 1 : scale;
    f->gain = scale;
    if (f->max == 0) {
        f->dgain = 32767.0;
    } else {
        f->dgain = 32767.0 / f->max;
    }
}

#ifndef VERSION_F2
unsigned int __tbl_AdxGainDataMax_f1_0[1] __asm__("AdxGainDataMax") __attribute__((section(".data.AdxGainDataMax"))) = {
    0x00001000U,
};
#endif
