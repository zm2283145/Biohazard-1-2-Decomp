// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_ShutdownFsThrd.c */
/* CRI ADX on the PS2: ending the file system thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_fs_thid adxm_id_fs
#include "sdk/libkernl/eekernel.h"

extern volatile int adxm_fs_thid;
extern volatile long long adxm_fs_exit_request;
extern volatile long long adxm_fs_exited;

/* Ends the file system thread: asks it to end, at a high priority and awake, until it has. */
// src: DW4 src/cri/adxps2.c adxm_ShutdownFsThrd
void adxm_ShutdownFsThrd(void) {
    while (adxm_fs_exited == 0) {
        adxm_fs_exit_request = 1;
        ChangeThreadPriority(adxm_fs_thid, 1);
        WakeupThread(adxm_fs_thid);
        ResumeThread(adxm_fs_thid);
    }
    adxm_fs_exited = 0;
    adxm_fs_exit_request = 0;
    adxm_fs_thid = 0;
}
