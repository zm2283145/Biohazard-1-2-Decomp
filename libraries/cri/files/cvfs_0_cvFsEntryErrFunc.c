// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsEntryErrFunc.c */
/* CRI file system (CVFS): registering the user's error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

/* Registers the user's error function and its argument; 0 takes it out. */
// src: DW4 src/cri/cvfs.c cvFsEntryErrFunc
void cvFsEntryErrFunc(CvFsErrFn func, void *obj) {
    if (func == 0) {
        cvfs_errfn = 0;
        cvfs_errobj = 0;
        return;
    }
    cvfs_errfn = func;
    cvfs_errobj = obj;
}
