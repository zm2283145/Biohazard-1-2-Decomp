// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > PS2RNA_Stop_f1.c */
/* CRI PS2RNA sound output: stopping.
   From a matched decomp.me scratch (decomp.me/scratch/9gKuN). */

typedef signed int Sint32;
typedef struct ps2rna_obj *PS2RNA;

void PS2RNA_SetPlaySw(PS2RNA rna, Sint32 sw);
void PS2RNA_SetTransSw(PS2RNA rna, Sint32 sw);

/* Stops the transfer to the output and its playing. */
// src: DECOMPME 9gKuN.c PS2RNA_Stop
void PS2RNA_Stop(PS2RNA rna) {
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_SetPlaySw(rna, 0);
}
