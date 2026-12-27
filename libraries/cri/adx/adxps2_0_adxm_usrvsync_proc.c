// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_usrvsync_proc.c */
/* CRI ADX on the PS2: the user vertical sync thread's function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "sdk/libkernl/eekernel.h"
#include "cri/svm.h"

extern volatile int adxm_usrvsync_busy;
extern volatile long long adxm_usrvsync_exit_request;
extern volatile long long adxm_usrvsync_exited;

void adxm_SleepThread(void);

volatile long long adxm_usrvsync_count = 0;

/* The user vertical sync thread: runs the user vertical sync servers each time it is woken, until it is asked to
   end. */
// src: DW4 src/cri/adxps2.c adxm_usrvsync_proc
void adxm_usrvsync_proc(void *arg) {
    while (adxm_usrvsync_exit_request == 0) {
        adxm_usrvsync_count++;
        adxm_usrvsync_busy = 1;
        SVM_ExecSvrUsrVsync();
        adxm_usrvsync_busy = 0;
        adxm_SleepThread();
    }
    adxm_usrvsync_exited = 1;
    ExitDeleteThread();
}
