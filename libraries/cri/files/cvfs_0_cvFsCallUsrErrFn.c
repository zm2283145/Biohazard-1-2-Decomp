// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsCallUsrErrFn.c */
/* CRI file system (CVFS): calling the user's error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

CvFsErrFn cvfs_errfn = 0;

void *cvfs_errobj = 0;

/* Hands a message and a code to the user's error function, if one is registered. */
// src: DW4 src/cri/cvfs.c cvFsCallUsrErrFn
void cvFsCallUsrErrFn(void *obj, const char *msg, int code) {
    if (cvfs_errfn != 0) {
        cvfs_errfn(cvfs_errobj, msg, code);
    }
}
