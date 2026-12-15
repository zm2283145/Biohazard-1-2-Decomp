// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_00BF4F48_f2.c */
/* CRI Sofdec effects: the size of the output buffer, by pitch and height. */
#define mwPlyFxSetOutBufPitchHeight func_00161280
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unit_width);

/* Sets the size of the output buffer by its pitch and height. */
// src: PES6 src/overlays/https/func_00BF4F48.c func_00BF4F48
void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int pitch, int height) {
    MWSFSFX_SetOutBufSize(ply, pitch, height, 0);
}
