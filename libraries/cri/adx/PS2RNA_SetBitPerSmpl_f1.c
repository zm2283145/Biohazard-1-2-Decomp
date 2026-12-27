// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* FILE 1 ONLY | libraries > cri > adx > PS2RNA_SetBitPerSmpl_f1.c */
/* CRI PS2RNA sound output: the sample size.
   From a matched decomp.me scratch (decomp.me/scratch/sK107). */

typedef signed int Sint32;
typedef struct ADXRNA_OBJ *ADXRNA;


void scePrintf(const char *fmt, ...);

char D_0021F560[48] = {
    "\120\123\062\122\116\101\137\123\145\164\102\151\164\120\145\162\123\155\160\154"
    "\072\040\156\157\164\040\163\165\160\160\157\162\164\040\045\144\040\142\160\163"
    "\012"
};

/* Reports any sample size other than 16 bits as not supported. */
// src: DECOMPME sK107.c PS2RNA_SetBitPerSmpl
void PS2RNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps) {
    if (bps != 16) {
        scePrintf(D_0021F560 /* "PS2RNA_SetBitPerSmpl: not support %d bps\n" */, bps);
    }
}
