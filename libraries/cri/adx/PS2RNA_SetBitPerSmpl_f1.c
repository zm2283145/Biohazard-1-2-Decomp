// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 1 ONLY | libraries > cri > adx > PS2RNA_SetBitPerSmpl_f1.c */
/* CRI PS2RNA sound output: the sample size.
   From a matched decomp.me scratch (decomp.me/scratch/sK107). */

typedef signed int Sint32;
typedef struct ADXRNA_OBJ *ADXRNA;

extern char D_0021F560[];

void scePrintf(const char *fmt, ...);

/* Reports any sample size other than 16 bits as not supported. */
// src: DECOMPME sK107.c PS2RNA_SetBitPerSmpl
void PS2RNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps) {
    if (bps != 16) {
        scePrintf(D_0021F560 /* "PS2RNA_SetBitPerSmpl: not support %d bps\n" */, bps);
    }
}
