// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* FILE 2 ONLY | libraries > cri > adx > PS2RNA_SetBitPerSmpl_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/sK107): sK107.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int Sint32;

typedef struct ps2rna_obj *PS2RNA;

void scePrintf(const char *fmt, ...);

char D_0021F560[48] = {
    "\120\123\062\122\116\101\137\123\145\164\102\151\164\120\145\162\123\155\160\154"
    "\072\040\156\157\164\040\163\165\160\160\157\162\164\040\045\144\040\142\160\163"
    "\012"
};

/* Takes only 16 bits per sample; anything else is reported and changes nothing. */
// src: DECOMPME sK107.c PS2RNA_SetBitPerSmpl
void PS2RNA_SetBitPerSmpl(PS2RNA rna, Sint32 bps)  {
    if (bps != 16) {
        /* @bug: bps is not passed to the format's %d. */
        scePrintf(D_0021F560 /* "PS2RNA_SetBitPerSmpl: not support %d bps\n" */);
    }
}
