// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Lock.c */
/* CRI Sofdec server: the thread lock.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/svm.h"

/* Takes the thread lock; always 1. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Lock
int MWSFSVM_Lock(void) {
    SVM_LockThrd();
    return 1;
}
