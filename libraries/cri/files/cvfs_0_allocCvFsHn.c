// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_allocCvFsHn.c */
/* CRI file system (CVFS): taking a file handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

/* A free file handle, 0 when all are taken. */
// src: DW4 src/cri/cvfs.c allocCvFsHn
CvFsHandle *allocCvFsHn(void) {
    int i;

    for (i = 0; i < CVFS_MAX_HANDLES; i++) {
        if (cvfs_handles[i].fd == 0) {
            break;
        }
    }
    if (i == CVFS_MAX_HANDLES) {
        return 0;
    }
    return &cvfs_handles[i];
}
