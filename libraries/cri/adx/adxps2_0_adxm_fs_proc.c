// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_fs_proc.c */
/* CRI ADX on the PS2: the file system thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "sdk/libkernl/eekernel.h"
#include "cri/svm.h"

extern volatile int adxm_fs_busy;
extern volatile long long adxm_fs_exit_request;
extern volatile long long adxm_fs_exited;
extern unsigned short adxm_fs_bgcolor;

void adxm_SleepThread(void);

volatile long long adxm_fs_count = 0;

/* The file system thread: runs the file system servers each time it is woken, until it is asked to end. With
   adxm_fs_bgcolor set, the background colour of the screen (the BGCOLOR register) shows while they run. */
// src: DW4 src/cri/adxps2.c adxm_fs_proc
void adxm_fs_proc(void *arg) {
    while (adxm_fs_exit_request == 0) {
        adxm_fs_count++;
        adxm_fs_busy = 1;
        if (adxm_fs_bgcolor != 0) {
            *(volatile unsigned long long *)0x120000E0 = adxm_fs_bgcolor;
        }
        SVM_ExecSvrFs();
        if (adxm_fs_bgcolor != 0) {
            *(volatile unsigned long long *)0x120000E0 = 0;
        }
        adxm_fs_busy = 0;
        adxm_SleepThread();
    }
    adxm_fs_exited = 1;
    ExitDeleteThread();
}
