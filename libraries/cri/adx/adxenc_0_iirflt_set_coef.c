// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_iirflt_set_coef.c */
/* CRI ADX encoder: the coefficients of the decoding filter.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c. */

typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

/* Sets the two prediction coefficients. */
// src: DW4 src/cri/adxenc.c iirflt_set_coef
void iirflt_set_coef(IirFilt *p, short k0, short k1) {
    p->k0 = k0;
    p->k1 = k1;
}
