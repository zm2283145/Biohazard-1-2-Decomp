// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv.c */
/* CRI SFX: a brightness table.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c. */
/* Fills a table that takes the video range of brightness (16 to 235) to 0 to 127, with 0 below it and 0x80 above. */
// src: DW4 src/cri/sfxcnv.c SFXCNV_MakeCcirFromY
void SFXCNV_MakeCcirFromY(unsigned char *t) {
    int i;
    for (i = 0; i < 16; i++) {
        t[i] = 0;
    }
    for (i = 16; i < 236; i++) {
        t[i] = (unsigned int)((float)(i - 16) * 0.582f);
    }
    for (i = 236; i < 256; i++) {
        t[i] = 0x80;
    }
}
