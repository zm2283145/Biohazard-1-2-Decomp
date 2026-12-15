// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > func_00130BB0_f2.c */
/* CRI ADXSTM streams: the size of a file.
   From a matched decomp.me scratch (decomp.me/scratch/BdjpC). */

typedef signed char Sint8;
typedef signed int Sint32;

Sint32 cvFsGetFileSize(const Sint8 *fname);

/* Stores the size of the file fname in bytes. Always 1. */
// src: DECOMPME BdjpC.c ADXSTM_GetFsizeByte
Sint32 ADXSTM_GetFsizeByte(const Sint8 *fname, Sint32 *fsize) {
    *fsize = cvFsGetFileSize(fname);

    return 1;
}
