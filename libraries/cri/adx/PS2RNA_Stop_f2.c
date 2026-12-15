// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > PS2RNA_Stop_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/9gKuN): 9gKuN.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int Sint32;

typedef struct ps2rna_obj *PS2RNA;

void PS2RNA_SetPlaySw(PS2RNA rna, Sint32 sw);
void PS2RNA_SetTransSw(PS2RNA rna, Sint32 sw);

/* Stops the sound output: first the transfer to the IOP, then the playing. */
// src: DECOMPME 9gKuN.c PS2RNA_Stop
void PS2RNA_Stop(PS2RNA rna)  {
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_SetPlaySw(rna, 0);
}
