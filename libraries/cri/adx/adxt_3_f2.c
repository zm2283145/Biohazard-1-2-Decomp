// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > adxt_3_f2.c */
/* CRI ADX player: playing from memory or a stream joint, and silence.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#define E02080810_ADXT_StartMemIdx_parameter_error D_0021D2E0
#define E02080812_ADXT_StartSj_parameter_error D_0021CB78
#define E8101207_can_t_create_sj_ADXT_StartMemIdx D_0021D310
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/cri_adxt.h"
#include "cri/string_2.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"
#define ADXT_MEM_SIZE 0x40000000 /* an in-memory stream of unknown length */
#define BSWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | ((x) << 24))

extern char E02080812_ADXT_StartSj_parameter_error[];
extern char E02080810_ADXT_StartMemIdx_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMemIdx[];

char D_0021CB78[40] = "E02080812 ADXT_StartSj: parameter error";

char D_0021D2E0[48] = "E02080810 ADXT_StartMemIdx: parameter error";

char D_0021D310[48] = "E8101207: can't create sj (ADXT_StartMemIdx)";

/* Stops the player and plays the data that comes in through a stream joint. */
// src: DW4 src/cri/adxt.c ADXT_StartSj
void ADXT_StartSj(AdxtObj *adxt, SfdSj *sj) {
    if (adxt == 0 || sj == 0) {
        ADXERR_CallErrFunc1(E02080812_ADXT_StartSj_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_SJ;
    adxt->lnkflg = 1;
    ADXCRS_Unlock();
}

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

/* Plays stream no of an ACX file in memory. */
// src: DW4 src/cri/adxt.c ADXT_StartMemIdx
void ADXT_StartMemIdx(AdxtObj *adxt, AcxHeader *acx, int no) {
    SfdSj *sj;

    if (adxt == 0 || acx == 0 || no < 0) {
        ADXERR_CallErrFunc1(E02080810_ADXT_StartMemIdx_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (no >= BSWAP32(acx->count) || no < 0) {
        return;
    }
    ADXCRS_Lock();
    sj = SJMEM_Create((char *)acx + BSWAP32((acx->ent + no)->ofst), ADXT_MEM_SIZE);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMemIdx);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0;
    ADXCRS_Unlock();
}
