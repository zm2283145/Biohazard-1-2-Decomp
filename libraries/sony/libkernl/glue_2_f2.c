// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > glue_2_f2.c */
/* The C library's lseek.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c. */
#define lseek func_001149D8

/* Always fails with -1: the C library's files are not connected to anything. */
// src: ICO sce/libkernl/glue.c close
int lseek(int fd, int offset, int whence) {
    return -1;
}
