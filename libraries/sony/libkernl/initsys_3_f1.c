// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libkernl > initsys_3_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define kCopy copy_whole_words_for_timer_mode_gated_kernel_patch_service

/* Copies size bytes as whole words; returns 0. */
// src: DW4 src/sony/libkernl/initsys.c kCopy
int kCopy(int *dst, int *src, unsigned int size)  {
    unsigned int i;
    size >>= 2;
    for (i = 0; i < size; i++) {
        *dst = *src;
        src++;
        dst++;
    }
    return 0;
}
