// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwl_callErrCb.c */
/* CRI Sofdec player: reporting an error message.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/svm.h"

/* Hands an error message to the server manager's report. */
// src: DW4 src/cri/mwsfsvr.c mwl_callErrCb
void mwl_callErrCb(const char *msg) {
    SVM_CallErr1(msg);
}
