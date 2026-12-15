// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_VsyncEnd.c */
/* CRI Sofdec server: releasing the sync lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/svm.h"

/* Releases the sync lock at the end of the vertical sync work. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_VsyncEnd
void mwsfsvr_VsyncEnd(void *obj) {
    SVM_UnlockSync();
}
