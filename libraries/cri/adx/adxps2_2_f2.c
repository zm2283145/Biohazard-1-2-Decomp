// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxps2_2_f2.c */
/* CRI ADX on the PS2: the functions the game can have called from the CRI threads. */
#include "cri/svm.h"

/* Sets the function that runs at each vertical sync. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrVsync
void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(1, 0, func, object);
}

/* Sets the function that runs when the CRI threads are idle. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrIdle
void ADXM_SetCbUsrIdle(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(7, 0, func, object);
}
