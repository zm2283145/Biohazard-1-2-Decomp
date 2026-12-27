// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > stream joint > sj_mem_f2.c */
/* CRI: a memory stream joint's error function, and PS2RNA_ClearBuf.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_mem.c. */

typedef struct SjMem {
    char pad0[0x8];
    void *uuid;                         /* 0x08 */
    char padC[0x10];
    void (*errfunc)(void *obj, int code);   /* 0x1C */
    void *errobj;                       /* 0x20 */
} SjMem;


int scePrintf(const char *format, ...);

char D_002260C8[40] = "PS2RNA_ClearBuf: not implemented\n";

/* Sets the function that is told about the joint's errors, and the object it gets. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057B48
void SJMEM_EntryErrFunc(SjMem *sj, void (*func)(void *obj, int code), void *obj) {
    sj->errfunc = func;
    sj->errobj = obj;
}

/* PS2RNA_ClearBuf: the PS2 output has no such call, so it only prints that. */
// src: FZERO src/dol/adx/sj_mem.c fn_80057D60
void func_0013E920(void) {
    scePrintf(D_002260C8 /* "PS2RNA_ClearBuf: not implemented\n" */);
}
