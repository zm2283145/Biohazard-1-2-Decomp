// cc: ee-gcc2.96 -O2 -g2 -Wall
/* FILE 2 ONLY | libraries > cri > adx > ADXB_DecodeHeaderSpsd_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/kZjx1): kZjx1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef signed char Sint8;

typedef short int Sint16;

typedef int Sint32;

typedef struct _adx_xpdobj ADX_XPDOBJ;

typedef ADX_XPDOBJ *ADXPD;

struct _adx_dec_para {
    Sint8 *ibuf;
    Sint32 niblk;
    Sint32 nch;
    Sint32 blksize;
    Sint32 blknsmpl;
    Sint8 *pcmbuf;
    Sint32 pcmbsize;
    Sint32 pcmbdist;
    Sint32 wpos;
    Sint32 nroom;
    Sint32 lp_nsmpl;
    Sint32 ndecsmpl;
};

typedef struct _adx_dec_para AdxDecPara;

typedef void *AHXSJD;

struct _adx_intbuf {
    Sint16 used;
    Sint16 hdcdflag;
    Sint32 stat;
    ADXPD xpd;
    Sint8 code;
    Sint8 bps;
    Sint8 nch;
    Sint8 blklen;
    Sint32 blknsmpl;
    Sint32 sfreq;
    Sint32 total_nsmpl;
    Sint16 cof;
    Sint16 rsv1;
    Sint32 lp_ins_nsmpl;
    Sint16 nloop;
    Sint16 lp_type;
    Sint32 lp_spos;
    Sint32 lp_sofst;
    Sint32 lp_epos;
    Sint32 lp_eofst;
    Sint32 maxnch;
    Sint16 *pcmbuf;
    Sint32 pcmbsize;
    Sint32 pcmbdist;
    AdxDecPara dp;
    void* (*getwrfunc)(void* obj, Sint32* wpos, Sint32* nroom, Sint32* nsmpl);
    void *getwrobj;
    void (*addwrfunc)(void* obj, Sint32 declen, Sint32 decsmpl);
    void *addwrobj;
    Sint32 total_ndecsmpl;
    Sint32 curwpos;
    Sint32 ndecsmpl;
    Sint32 ndeclen;
    Sint16 fmttype;
    Sint16 cdctype;
    Sint16 k0;
    Sint16 km;
    Sint16 ka;
    AHXSJD sjdh;
    Sint32 ahxdecsmpl;
    Sint32 ahxsvrfreq;
};

typedef struct _adx_intbuf ADX_BASIC;

typedef ADX_BASIC *ADXB;

Sint32 ADX_DecodeInfoSpsd(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps, Sint8 *blksize,
                          Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl, Sint32 *nsmpl_blk, Sint16 *cdc);

/* Reads an SPSD stream's header into the decoder. Returns the header's length, or 0 for a bad header. */
// src: DECOMPME kZjx1.c ADXB_DecodeHeaderSpsd
Sint32 ADXB_DecodeHeaderSpsd(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen)  {
    Sint16 dlen;
    Sint32 ret;

    adxb->hdcdflag = 1;
    ret = ADX_DecodeInfoSpsd(ibuf, ibuflen, &dlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch, &adxb->sfreq,
                             &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype);
    if (ret < 0) {
        return 0;
    }
    adxb->cof = 0;
    adxb->nloop = adxb->lp_type = 0;
    adxb->lp_ins_nsmpl = adxb->lp_spos = adxb->lp_sofst = adxb->lp_epos = adxb->lp_eofst = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->dp.pcmbuf = (Sint8 *)adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    adxb->total_ndecsmpl = 0;
    adxb->fmttype = 2;
    return dlen;
}
