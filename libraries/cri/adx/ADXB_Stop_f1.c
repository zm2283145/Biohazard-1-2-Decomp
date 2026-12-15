// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > ADXB_Stop_f1.c */
/* CRI ADX decoder: stopping.
   From a matched decomp.me scratch (decomp.me/scratch/TeW2R). */

typedef signed char Sint8;
typedef signed short Sint16;
typedef signed int Sint32;
typedef struct _adx_xpdobj *ADXPD;

typedef struct _adx_dec_para
{ /* 0x30 */
	/* 0x00 */ Sint8 *ibuf;
	/* 0x04 */ Sint32 niblk;
	/* 0x08 */ Sint32 nch;
	/* 0x0c */ Sint32 blksize;
	/* 0x10 */ Sint32 blknsmpl;
	/* 0x14 */ Sint8 *pcmbuf;
	/* 0x18 */ Sint32 pcmbsize;
	/* 0x1c */ Sint32 pcmbdist;
	/* 0x20 */ Sint32 wpos;
	/* 0x24 */ Sint32 nroom;
	/* 0x28 */ Sint32 lp_nsmpl;
	/* 0x2c */ Sint32 ndecsmpl;
} AdxDecPara;

typedef struct _adx_intbuf
{ /* 0xb0 */
	/* 0x00 */ Sint16 used;
	/* 0x02 */ Sint16 hdcdflag;
	/* 0x04 */ Sint32 stat;
	/* 0x08 */ ADXPD xpd;
	/* 0x0c */ Sint8 code;
	/* 0x0d */ Sint8 bps;
	/* 0x0e */ Sint8 nch;
	/* 0x0f */ Sint8 blklen;
	/* 0x10 */ Sint32 blknsmpl;
	/* 0x14 */ Sint32 sfreq;
	/* 0x18 */ Sint32 total_nsmpl;
	/* 0x1c */ Sint16 cof;
	/* 0x1e */ Sint16 rsv1;
	/* 0x20 */ Sint32 lp_ins_nsmpl;
	/* 0x24 */ Sint16 nloop;
	/* 0x26 */ Sint16 lp_type;
	/* 0x28 */ Sint32 lp_spos;
	/* 0x2c */ Sint32 lp_sofst;
	/* 0x30 */ Sint32 lp_epos;
	/* 0x34 */ Sint32 lp_eofst;
	/* 0x38 */ Sint32 maxnch;
	/* 0x3c */ Sint16 *pcmbuf;
	/* 0x40 */ Sint32 pcmbsize;
	/* 0x44 */ Sint32 pcmbdist;
	/* 0x48 */ AdxDecPara dp;
	/* 0x78 */ void* (*getwrfunc)();
	/* 0x7c */ void *getwrobj;
	/* 0x80 */ void (*addwrfunc)();
	/* 0x84 */ void *addwrobj;
	/* 0x88 */ Sint32 total_ndecsmpl;
	/* 0x8c */ Sint32 curwpos;
	/* 0x90 */ Sint32 ndecsmpl;
	/* 0x94 */ Sint32 ndeclen;
	/* 0x98 */ Sint16 fmttype2;
	/* 0x9a */ Sint16 cdctype2;
	/* 0x9c */ Sint32 k0;
	           Sint32 total_decsmpl;
               Sint32 total_decdtlen;
               Sint16 fmttype;
               Sint16 cdctype;
} ADX_BASIC;

typedef ADX_BASIC *ADXB;

void ADXPD_Stop(ADXPD xpd);

/* Stops the decoder and its data expander. */
// src: DECOMPME TeW2R.c ADXB_Stop
void ADXB_Stop(ADXB adxb) {
    ADXPD_Stop(adxb->xpd);

    adxb->stat = 0;
}
