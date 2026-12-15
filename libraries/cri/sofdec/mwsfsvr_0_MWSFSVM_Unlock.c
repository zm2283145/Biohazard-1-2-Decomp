// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Unlock.c */
/* CRI Sofdec server: taking a lock word.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/svm.h"

/* Despite its name takes a lock word: sets it to 1 and returns 1 when it was free, else 0. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Unlock
int MWSFSVM_Unlock(int *flag) {
    return SVM_TestAndSet(flag);
}
