// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libgraph > libgraph_6_f2.c */
/* main: Sony and C runtime library code (libgraph). */
#define _Error _sceMpegError

typedef struct MCRefDesc {
    void *dst;
    int xoff;
    int rows0;
    int rows1;
    int stride;
    void *src0;
    void *src1;
} MCRefDesc;

typedef struct MCRecord_001054A8 {
    int refBuf;
    int ipuBuf;
    void *srcAddr[2][4];
    void (*lumaFn[4])(MCRefDesc *);
    void (*chromaFn[4])(MCRefDesc *);
    MCRefDesc luma[4];
    MCRefDesc chroma[4];
    int dst;
    int count;
    int intra;
    int coded;
    int busy;
    int skip;
} MCRecord_001054A8;

typedef struct Mpeg54A8 {
    char pad0[0x5A8];
    MCRecord_001054A8 rec[2];
    int cur;
    char pad82C[0x834 - 0x82C];
    int refBlockp;
} Mpeg54A8;

extern void _Error(Mpeg54A8 *mp, char *str);
extern void _copyRefImage(int dst, int src);
extern void _copyAddRefImage(int dst, int src, int res);

extern char D_00226630[];

/* Runs the motion compensation of one macroblock: predicts its luma and chroma blocks, then writes the decoded
   block, the prediction or their sum to the picture. */
// src: SYPHON src/lib/libgraph/libgraph_6.c _doMC
void _doMC(Mpeg54A8 *mp, int idx) {
    int i;

    if (mp->rec[idx].busy != 0) {
        for (i = 0; i < mp->rec[idx].count; i++) {
            mp->rec[idx].lumaFn[i](&mp->rec[idx].luma[i]);
            mp->rec[idx].chromaFn[i](&mp->rec[idx].chroma[i]);
        }
    }
    if (mp->rec[idx].intra != 0 && mp->rec[idx].skip != 0) {
        _Error(mp, D_00226630 /* "intra && skip MB" */);
    }
    if (mp->rec[idx].intra != 0) {
        _copyRefImage(mp->rec[idx].dst, mp->rec[idx].ipuBuf);
    } else if (mp->rec[idx].skip != 0) {
        _copyRefImage(mp->rec[idx].dst, mp->refBlockp);
    } else {
        _copyAddRefImage(mp->rec[idx].dst, mp->refBlockp, mp->rec[idx].ipuBuf);
    }
}
