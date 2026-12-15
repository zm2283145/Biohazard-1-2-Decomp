// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxau_scan.c */
/* CRI ADX decoder: setting the decoder up for an AU file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxau.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

int ADX_DecodeInfoAu(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                     signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, int *fmt);

/* Reads an AU header into the decoder, without a loop; returns where the samples start, 0 for a bad header. */
// src: DW4 src/cri/adxau.c ADXB_DecodeHeaderAu
int ADXB_DecodeHeaderAu(AdxbObj *adxb, unsigned char *hdr, int size) {
    short hdrlen;
    int fmt;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoAu(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                         &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &fmt) < 0) {
        return 0;
    }
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->cof = 0;
    adxb->lp_type = 0;
    adxb->nloop = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->fmttype = ADXB_FORMAT_AU;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->curwpos = 0;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->cdctype = fmt;
    return hdrlen;
}
