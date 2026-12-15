// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_releaseCvFsHn.c */
/* CRI file system (CVFS): giving a file handle back.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

/* Gives a file handle back. */
// src: DW4 src/cri/cvfs.c releaseCvFsHn
void releaseCvFsHn(CvFsHandle *hdl) {
    hdl->fd = 0;
    hdl->vtbl = 0;
}
