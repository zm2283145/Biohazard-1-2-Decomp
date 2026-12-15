// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxaiff_scan.c */
/* CRI ADX decoder: setting the decoder up for an AIFF file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxaiff.c. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

enum AdxbAiffFmt {
    ADXB_AIFF_PCM_16 = 0,
    ADXB_AIFF_PCM_8 = 1
};

int ADX_DecodeInfoAiff(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                       signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl);
void ADXB_ExecOneAiff16(AdxbObj *adxb);
void ADXB_ExecOneAiff8(AdxbObj *adxb);

/* Reads an AIFF header into the decoder, without a loop; returns where the samples start, 0 for a bad header. */
// src: DW4 src/cri/adxaiff.c ADXB_DecodeHeaderAiff
int ADXB_DecodeHeaderAiff(AdxbObj *adxb, unsigned char *hdr, int size) {
    short hdrlen;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoAiff(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                           &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl) < 0) {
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
    adxb->fmttype = ADXB_FORMAT_AIFF;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->curwpos = 0;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    if (adxb->bps == 8) {
        adxb->cdctype = ADXB_AIFF_PCM_8;
    } else {
        adxb->cdctype = ADXB_AIFF_PCM_16;
    }
    return hdrlen;
}

/* One decode step, by the sample size. */
// src: DW4 src/cri/adxaiff.c ADXB_ExecOneAiff
void ADXB_ExecOneAiff(AdxbObj *adxb) {
    if (adxb->cdctype == ADXB_AIFF_PCM_8) {
        ADXB_ExecOneAiff8(adxb);
        return;
    }
    ADXB_ExecOneAiff16(adxb);
}
