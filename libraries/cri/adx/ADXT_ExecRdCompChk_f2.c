// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > ADXT_ExecRdCompChk_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/yHHqA): yHHqA.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define NULL 0

typedef signed char Sint8;
typedef int Sint32;

typedef struct ADXSJD_OBJ *ADXSJD;
typedef struct ADXSTM_OBJ *ADXSTM;

/* the ADXT handle, up to the members used here */
typedef struct _adx_talk {
    /* 0x00 */ Sint8 used;
    /* 0x01 */ Sint8 stat;
    /* 0x02 */ Sint8 pmode;
    /* 0x03 */ Sint8 maxnch;
    /* 0x04 */ ADXSJD sjd;
    /* 0x08 */ ADXSTM stm;
} ADX_TALK;

typedef ADX_TALK *ADXT;

Sint32 ADXT_GetStat(ADXT adxt);
void ADXSJD_TermSupply(ADXSJD sjd);
Sint32 ADXSTM_GetStat(ADXSTM stm);

/* Tells the decoder that no more data comes: in play modes 0 and 1 when the stream has read everything (status 3),
   in mode 2 at once. */
// src: DECOMPME yHHqA.c ADXT_ExecRdCompChk
void ADXT_ExecRdCompChk(ADXT adxt)  {
    Sint8 pmode;

    if ((adxt->stm == NULL) || (ADXT_GetStat(adxt) == 0)) {
        return;
    }

    pmode = adxt->pmode;

    switch (pmode) {
    case 0:
    case 1:
        if (ADXSTM_GetStat(adxt->stm) == 3) {
            ADXSJD_TermSupply(adxt->sjd);
        }
        break;
    case 2:
        ADXSJD_TermSupply(adxt->sjd);
        break;
    case 3:
    case 4:
    default:
        break;
    }
}
