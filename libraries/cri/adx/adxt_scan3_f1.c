// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > adxt_scan3_f1.c */
/* CRI ADX player: silence. */
#include "cri/cri_adxt.h"
#include "cri/string_2.h"

#ifndef VERSION_F2    /* File 2 builds it from its own file */
/* Puts silent ADX blocks (18 bytes for 32 samples of one channel) into the input, in two goes because the ring
   buffer can wrap. Returns how many samples fitted. */
// src: DW4 src/cri/adxt.c ADXT_InsertSilence
int ADXT_InsertSilence(AdxtObj *adxt, int nch, int nsmpl) {
    SfdSj *sj;
    SfdSjChunk ck;
    SfdSjChunk rest;
    int flen;
    int total;
    int done;
    int n;
    int nblk;

    sj = adxt->sji;
    if (sj == 0) {
        return 0;
    }
    nblk = nsmpl / 32;
    flen = nch * 18;
    total = nblk * flen;
    done = 0;
    sj->vtbl->getChunk(sj, 0, total, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, 1, &ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
    done += n;
    sj->vtbl->getChunk(sj, 0, total - done, &ck);
    n = ck.len / flen * flen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &rest);
    sj->vtbl->putChunk(sj, 1, &ck);
    sj->vtbl->ungetChunk(sj, 0, &rest);
    done += n;
    return done / flen * 32;
}
#endif
