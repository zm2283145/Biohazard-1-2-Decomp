// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > stream joint > sj_rbf_f2.c */
/* CRI: a ring buffer stream joint's type and error function.
   From fzero-gx-decomp (CC0): src/dol/adx/sj_rbf.c. */
#define SJRBF_EntryErrFunc func_0013F6A0
#define SJRBF_GetUuid func_0013F698

typedef struct SjRbf {
    char pad0[0x8];
    void *uuid;                         /* 0x08 */
    char padC[0x2C];
    void (*errfunc)(void *obj, int code);   /* 0x38 */
    void *errobj;                       /* 0x3C */
} SjRbf;

/* Sets the function that is told about the joint's errors, and the object it gets. */
// src: FZERO src/dol/adx/sj_rbf.c fn_80058434
void SJRBF_EntryErrFunc(SjRbf *sj, void (*func)(void *obj, int code), void *obj) {
    sj->errfunc = func;
    sj->errobj = obj;
}

/* The identifier that tells what kind of joint this is. */
// src: FZERO src/dol/adx/sj_rbf.c fn_80058440
void *SJRBF_GetUuid(SjRbf *sj) {
    return sj->uuid;
}
