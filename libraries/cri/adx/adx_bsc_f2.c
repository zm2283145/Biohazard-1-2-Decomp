// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_f2.c */
/* CRI ADX: single values read from the handles of the decoder, the file streams and the output.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c. */
#define ADXB_GetBlkSmpl func_00124BA8
#define ADXB_GetSfreq func_00124B30
#define ADXSJD_GetDecDtLen func_0012D398
#define ADXSJD_GetDecPos func_0012D3B0
#define ADXSTM_GetSj func_00130AD0
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

typedef struct Ps2Rna {
    char pad0[0x28];
    int sfreq;      /* 0x28 */
} Ps2Rna;

/* The stream joint a file stream reads into. */
// src: FZERO src/dol/adx/adx_bsc.c fn_80045414
SfdSj *ADXSTM_GetSj(AdxStmObj *stm) {
    return stm->sj;
}

/* The position set by ADXSJD_SetDecPos. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454D4
int ADXSJD_GetDecPos(AdxSjdObj *sjd) {
    return sjd->decpos;
}

/* How many bytes of ADX data have been decoded. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC
int ADXSJD_GetDecDtLen(AdxSjdObj *sjd) {
    return sjd->total_decdtlen;
}

/* The sample rate of an output. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454FC
int func_0013EDA0(Ps2Rna *rna) {
    return rna->sfreq;
}

/* How many samples of one channel a block holds. */
// src: FZERO src/dol/adx/adx_bsc.c fn_80045514
int ADXB_GetBlkSmpl(AdxbObj *adxb) {
    return adxb->blknsmpl;
}

/* The sample rate of the data. */
// src: FZERO src/dol/adx/adx_bsc.c fn_80045594
int ADXB_GetSfreq(AdxbObj *adxb) {
    return adxb->sfreq;
}
