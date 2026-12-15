// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00130A88_f2.c */
/* CRI ADXSTM streams: the read position.
   From a matched decomp.me scratch (decomp.me/scratch/BdjpC). */

typedef signed int Sint32;
typedef void *ADXSTM;

Sint32 ADXSTM_Tell(ADXSTM stm);

/* Stores the stream's read position in sectors. Always 1. */
// src: DECOMPME BdjpC.c ADXSTM_GetFsizeByte
Sint32 ADXSTM_GetCurSct(ADXSTM stm, Sint32 *nsct) {
    *nsct = ADXSTM_Tell(stm);

    return 1;
}
