// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sjrbf.c */
/* CRI ring buffer joint (SJRBF): its extra size and flow counts, and the error report of the SJUNI joint.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjrbf.c. */
#include "cri/sj.h"

typedef struct SjRbfObj SjRbfObj;

typedef struct SjRbfVtbl {
    void *reserved[3];
    void (*destroy)(SjRbfObj *sj);
    const char *(*getUuid)(SjRbfObj *sj);
    void (*reset)(SjRbfObj *sj);
    void (*getChunk)(SjRbfObj *sj, int line, int nbyte, SfdSjChunk *ck);
    void (*ungetChunk)(SjRbfObj *sj, int line, SfdSjChunk *ck);
    void (*putChunk)(SjRbfObj *sj, int line, SfdSjChunk *ck);
    int (*getNumData)(SjRbfObj *sj, int line);
    int (*isGetChunk)(SjRbfObj *sj, int line, int nbyte, int *rbyte);
    void (*entryErrFunc)(SjRbfObj *sj, SjErrFunc func, void *obj);
} SjRbfVtbl;

struct SjRbfObj {
    const SjRbfVtbl *vtbl;
    int used;
    const char *uuid;
    int ndata;
    int nfree;
    int wpos;
    int rpos;
    char *buf;
    int bsize;
    int xsize;
    int flowcnt[2][2];
    SjErrFunc err;
    void *errobj;
};

char D_0021F708[16] = "SJUNI Error";

/* Reports an error of an SJUNI joint. DW4's SJRBF_Error has the same shape. */
// src: DW4 src/cri/sjrbf.c SJRBF_Error
void SJUNI_Error(void *obj, int code) {
    SJERR_CallErr(D_0021F708 /* "SJUNI Error" */);
}

/* The size of the area behind the ring that repeats its start. */
// src: DW4 src/cri/sjrbf.c SJRBF_GetXtrSize
int SJRBF_GetXtrSize(SfdSj *sj) {
    return ((SjRbfObj *)sj)->xsize;
}

/* Sets one of the counts of bytes that went through a line, taken out or put in. */
// src: DW4 src/cri/sjrbf.c SJRBF_SetFlowCnt
void SJRBF_SetFlowCnt(SfdSj *sj, int line, int flow, int cnt) {
    ((SjRbfObj *)sj)->flowcnt[line][flow] = cnt;
}

/* One of the counts of bytes that went through a line. */
// src: DW4 src/cri/sjrbf.c SJRBF_GetFlowCnt
int SJRBF_GetFlowCnt(SfdSj *sj, int line, int flow) {
    return ((SjRbfObj *)sj)->flowcnt[line][flow];
}
