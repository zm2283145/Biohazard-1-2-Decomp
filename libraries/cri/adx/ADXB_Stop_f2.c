// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > ADXB_Stop_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/TeW2R): TeW2R.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int Sint32;

typedef struct _adx_xpdobj *ADXPD;

/* the ADX decoder, up to the members used here */
typedef struct {
    /* 0x00 */ short used;
    /* 0x02 */ short hdcdflag;
    /* 0x04 */ Sint32 stat;
    /* 0x08 */ ADXPD xpd;
} ADX_BASIC;

typedef ADX_BASIC *ADXB;

void ADXPD_Stop(ADXPD xpd);

/* Stops the ADX decoder and its block expander. */
// src: DECOMPME TeW2R.c ADXB_Stop
void ADXB_Stop(ADXB adxb)  {
    ADXPD_Stop(adxb->xpd);
    adxb->stat = 0;
}
