// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhdr_scan2.c */
/* CRI MPV movie decoder: the buffer for a picture's user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c. */
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Sets the buffer that takes a copy of each picture's user data. */
// src: DW4 src/cri/mpvhdr.c MPV_SetPicUsrBuf
void MPV_SetPicUsrBuf(MpvHn *mpv, char *buf, int size) {
    M2vPicUsr *usr = &mpv->picusr;

    usr->buf = buf;
    usr->size = size;
    usr->len = 0;
}
