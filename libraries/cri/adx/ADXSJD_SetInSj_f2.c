// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > ADXSJD_SetInSj_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/Pt3cn): Pt3cn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define ADXB_SetAc3InSj func_00122B00
#define ADXB_SetAhxInSj notify_optional_AHX_plugin_of_outer_input_stream_replacement

typedef signed char Sint8;

typedef struct ADXB_OBJ *ADXB;
typedef struct SJ_OBJ *SJ;

/* the stream joint decoder, up to the members used here */
typedef struct {
    /* 0x00 */ Sint8 used;
    /* 0x01 */ Sint8 state;
    /* 0x02 */ Sint8 maxnch;
    /* 0x03 */ Sint8 unk3;
    /* 0x04 */ ADXB adxb;
    /* 0x08 */ SJ unk8; /* the input stream joint */
} ADXSJD_OBJ;

typedef ADXSJD_OBJ *ADXSJD;

void ADXB_SetAhxInSj(ADXB adxb, SJ sj);
void ADXB_SetAc3InSj(ADXB adxb, SJ sj);

/* Sets the decoder's input stream joint and tells the AHX and AC-3 decoders about it. */
// src: DECOMPME Pt3cn.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj)  {
    sjd->unk8 = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}
