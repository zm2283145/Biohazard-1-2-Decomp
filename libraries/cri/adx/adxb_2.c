// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxb_2.c */
/* CRI ADX decoder (ADXB): starting a run of ADX blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c,
   changed to Outbreak's version: its ADXPD_EntryMono takes no right-channel buffer (decomp.me/scratch/U1KjU has that
   form), and ADXB_EvokeDecode has no Pro Logic II branch. */
#define ADXB_EvokeExpandMono configure_and_request_ADXB_mono_predictor_output_window_candidate
#define ADXB_EvokeDecode admit_ADXB_predictor_block_count_against_input_output_and_sample_budgets_candidate
#include "cri/adxb_ob.h" /* Outbreak's layout */

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Outbreak's ADXPD_EntryMono */
int configure_idle_ADX_predictor_mono_input_count_and_output_candidate(AdxPdObj *pd, unsigned char *ibuf, int nblk,
                                                                       short *obuf);
void ADXB_EvokeExpandSte(AdxbObj *obj, int n);

/* Starts the expander on n mono blocks. */
// src: DW4 src/cri/adxb.c ADXB_EvokeExpandMono
void ADXB_EvokeExpandMono(AdxbObj *obj, int n) {
    AdxPdObj *pd;
    AdxDecPara *buf;
    buf = &obj->dp;
    pd = obj->xpd;
    configure_idle_ADX_predictor_mono_input_count_and_output_candidate(pd, (unsigned char *)buf->ibuf, n,
                                                                       buf->pcmbuf + buf->wpos);
    ADXPD_Start(pd);
}

/* Works out how many blocks fit the input, the free room, the end of the buffer and the samples left, and starts the
   expander on them. */
// src: DW4 src/cri/adxb.c ADXB_EvokeDecode
void ADXB_EvokeDecode(AdxbObj *obj) {
    AdxDecPara *buf = &obj->dp;
    int nblk;
    int size;
    int blksmpl;
    int pos;
    int end;
    int endblk;
    int sizeblk;
    int rest;
    int lim;
    int sizesmpl;
    int n;

    nblk = buf->niblk / buf->nch;
    size = buf->pcmbsize;
    blksmpl = buf->blknsmpl;
    pos = buf->wpos;
    end = buf->lp_nsmpl;

    endblk = (end + blksmpl - 1) / blksmpl;
    sizeblk = (size - pos + blksmpl - 1) / blksmpl;
    rest = blksmpl - (end + blksmpl - 1) % blksmpl - 1;

    lim = buf->nroom;
    sizesmpl = sizeblk * blksmpl;

    if (endblk < sizeblk) {
        if (pos + sizesmpl - rest < size) {
            sizeblk += 1;
        }
    }
    if (end < lim) {
        lim += rest;
    }

    n = MIN(lim / blksmpl, nblk);
    n = MIN(endblk, n);
    n = MIN(sizeblk, n);

    if (buf->nch == 2) {
        ADXB_EvokeExpandSte(obj, n);
    } else {
        ADXB_EvokeExpandMono(obj, n);
    }
}
