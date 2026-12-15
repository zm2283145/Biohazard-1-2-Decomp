// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_DeleteVint.c */
/* CRI Sofdec server: taking off its vertical interrupt function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/svm.h"

enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

extern int mwsfsvr_vint_svr_id;

/* Takes the registered vertical interrupt function off the server. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_DeleteVint
void MWSFSVM_DeleteVint(void) {
    SVM_DelCbSvr(SVM_SVR_VINT, mwsfsvr_vint_svr_id);
}
