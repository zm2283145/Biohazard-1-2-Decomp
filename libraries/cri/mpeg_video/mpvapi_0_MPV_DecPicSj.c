// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_DecPicSj.c */
/* CRI MPV movie decoder: decoding a picture from a stream joint.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c. */
#include "cri/mpv.h"

/* Not supported in this build: always -1. */
// src: DW4 src/cri/mpvapi.c MPV_DecPicSj
int MPV_DecPicSj(MpvHn *mpv, SfdSj *sj, struct SfdFrmPara *para) {
    return -1;
}
