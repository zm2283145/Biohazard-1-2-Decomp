// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > mpv_f2.c */
/* CRI MPV movie decoder: checking a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c. */
#define mpv_cur_hn mpvlib_mpvobj
#include "cri/mpv_ob.h" /* Outbreak's layout */

extern MpvHn *mpv_cur_hn;

/* Checks a decoder handle: 0 when it is in use, else -1. Keeps it as the current one either way. */
// src: DW4 src/cri/mpv.c MPVLIB_CheckHn
int MPVLIB_CheckHn(MpvHn *hn) {
    mpv_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    if (hn->stat != MPV_HN_USED) {
        return -1;
    }
    return 0;
}
