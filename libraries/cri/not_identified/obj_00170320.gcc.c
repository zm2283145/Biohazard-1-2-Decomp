// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00170320.gcc.c */
/* CRI's MPEG video decoder (MPV): the picture size, and an empty step of the start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00170320.gcc.c. */
#define func_001704B8 MPV_GetDctCnt
#define func_00170540 mpvlib_AllocLc
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* The picture's width and height from the sequence header. */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_001704B8
void func_001704B8(MpvHn *mpv, int *width, int *height) {
    MpvSeqInf *seq = &mpv->seq;

    *width = seq->width;
    *height = seq->height;
}

/* An empty function in the original. */
// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_00170540
void func_00170540() {
}
