// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_00BF4F48_1_f2.c */
/* CRI Sofdec effects: the size of the output buffer, by width and height. */
#define mwPlyFxSetOutBufSize func_00161318
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unit_width);

/* Sets the size of the output buffer by its width and height. */
// src: PES6 src/overlays/https/func_00BF4F48.c func_00BF4F48
void mwPlyFxSetOutBufSize(MwsfdPly *ply, int width, int height) {
    MWSFSFX_SetOutBufSize(ply, width, height, 0);
}
