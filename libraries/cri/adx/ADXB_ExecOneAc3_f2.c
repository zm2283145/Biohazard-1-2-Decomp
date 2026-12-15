// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > ADXB_ExecOneAc3_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/vJ0yf): vJ0yf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int Sint32;

/* the ADX decoder, up to the member used here */
typedef struct {
    /* 0x00 */ char pad0[0xBC];
    /* 0xBC */ Sint32 unkBC; /* the AC-3 decoder, 0 without one */
} ADXB_OBJ;

typedef ADXB_OBJ *ADXB;

extern void (*ac3execfunc)();

/* Runs the AC-3 decoder once, when the stream has one. */
// src: DECOMPME vJ0yf.c ADXB_ExecOneAc3
void ADXB_ExecOneAc3(ADXB adxb)  {
    if (adxb->unkBC != 0) {
        ac3execfunc();
    }
}
