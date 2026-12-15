// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_EntryMainFunc.c */
/* CRI Sofdec server: its main function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/svm.h"

enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

extern int mwsfsvr_main_svr_id;

/* Registers a function to run in the main server and keeps its number. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_EntryMainFunc
void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj) {
    mwsfsvr_main_svr_id = SVM_SetCbSvr(SVM_SVR_MAIN, fn, obj);
}
