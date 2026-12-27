// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxcrs.c */
/* CRI ADXCRS: the critical section of the ADX libraries.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxcrs.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define adxcrs_lock_cnt adxcrs_lvl
#endif
#include "cri/adxcrs.h"
#include "cri/svm.h"

extern int adxcrs_lock_cnt;

#ifdef VERSION_F2
int adxcrs_lvl = 0;
#else
int adxcrs_lock_cnt = 0;
#endif

/* Clears the lock count. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Init
void ADXCRS_Init(void) {
    adxcrs_lock_cnt = 0;
}

/* Enters the critical section. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Lock
void ADXCRS_Lock(void) {
    SVM_Lock();
}

/* Leaves the critical section. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Unlock
void ADXCRS_Unlock(void) {
    SVM_Unlock();
}
