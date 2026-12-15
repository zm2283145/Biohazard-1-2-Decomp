// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > cri > not identified > glue_1_f2.c */
/* Two functions that return a constant: one of the C library's system calls, and one of the Sofdec user output.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c. */
#define sfuo_IsPrepEnd f2_func_00178840

/* Always fails with -1. It stands between close and lseek. */
// src: ICO sce/libkernl/glue.c close
int func_001149D0(void) {
    return -1;
}

/* Whether the user output is prepared: always 1. */
// src: ICO sce/libkernl/glue.c getpid
int sfuo_IsPrepEnd(void) {
    return 1;
}
