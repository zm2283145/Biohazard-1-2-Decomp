// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsvr_2_f2.c */
/* CRI Sofdec server: its vertical sync function. */
#include "cri/svm.h"

enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

extern int mwsfsvr_vsync_svr_id;

/* Registers a function to run at each vertical sync and keeps its number. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_EntryVfunc
void MWSFSVM_EntryVfunc(SvmSvrFunc fn, void *obj) {
    mwsfsvr_vsync_svr_id = SVM_SetCbSvr(SVM_SVR_VSYNC, fn, obj);
}
