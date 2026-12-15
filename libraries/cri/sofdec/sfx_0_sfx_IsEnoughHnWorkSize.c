// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_sfx_IsEnoughHnWorkSize.c */
/* CRI SFX: the size of a handle's work memory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c. */
/* Whether the work memory is large enough for a handle: 0x181F bytes, whatever the picture size. */
// src: DW4 src/cri/sfx.c sfx_IsEnoughHnWorkSize
int sfx_IsEnoughHnWorkSize(int wksize, int a, int b) {
    return wksize >= 0x181F;
}
