// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxac3.c */
/* CRI ADX decoder: the AC-3 part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxac3.c. */
#define adxb_ac3_execfn ac3execfunc
#include "cri/adxb_ob.h" /* Outbreak's layout */

#define ADXB_AC3_FRMSMPL 1536

extern void (*adxb_ac3_execfn)(AdxbObj *adxb);

void (*ac3execfunc)(AdxbObj *adxb) = 0;

/* One decode step of an AC-3 stream, through the registered decoder. */
// src: DW4 src/cri/adxac3.c ADXB_ExecOneAc3
void ADXB_ExecOneAc3(AdxbObj *adxb) {
    if (adxb->ac3 != 0) {
        adxb_ac3_execfn(adxb);
    }
}

/* AC-3 carries no header ADXB can read: the stream is taken as mono 16-bit 48 kHz in 1536-sample frames. */
// src: DW4 src/cri/adxac3.c ADXB_DecodeHeaderAc3
int ADXB_DecodeHeaderAc3(AdxbObj *adxb, unsigned char *hdr, int size) {
    if (adxb->ac3 == 0) {
        return 0;
    }
    adxb->hdcdflag = 1;
    adxb->sfreq = 48000;
    adxb->nch = 1;
    adxb->bps = 16;
    adxb->total_nsmpl = 0x7FFFFFFF;
    adxb->blklen = 127;
    adxb->blknsmpl = ADXB_AC3_FRMSMPL;
    adxb->fmttype = ADXB_FORMAT_AC3;
    adxb->dp.nch = 1;
    adxb->dp.blksize = 127;
    adxb->dp.blknsmpl = ADXB_AC3_FRMSMPL;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    adxb->cof = 0;
    adxb->nloop = 0;
    adxb->lp_type = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->lp_spos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_eofst = 0;
    adxb->total_ndecsmpl = 0;
    return 1;
}
