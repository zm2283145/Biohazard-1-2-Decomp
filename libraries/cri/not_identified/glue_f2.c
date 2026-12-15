// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > glue_f2.c */
/* Two functions that return a constant: the C library's close, and one of the Sofdec user output.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c. */
#define close func_001149C8
#define sfuo_IsTerm f2_func_001787B8

/* Always fails with -1: the C library's files are not connected to anything. */
// src: ICO sce/libkernl/glue.c close
int close(int fd) {
    return -1;
}

/* Whether the user output has ended: always 1. */
// src: ICO sce/libkernl/glue.c getpid
int sfuo_IsTerm(void) {
    return 1;
}
