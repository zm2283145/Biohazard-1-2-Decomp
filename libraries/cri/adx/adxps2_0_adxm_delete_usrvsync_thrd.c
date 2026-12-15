// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_delete_usrvsync_thrd.c */
/* CRI ADX on the PS2: ending the user vertical sync thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_usrvsync_thid adxm_id_usrvsync
#include "sdk/libkernl/eekernel.h"

extern volatile int adxm_usrvsync_thid;
extern volatile long long adxm_usrvsync_exit_request;
extern volatile long long adxm_usrvsync_exited;

/* Ends the user vertical sync thread: asks it to end, at a high priority and awake, until it has. */
// src: DW4 src/cri/adxps2.c adxm_delete_usrvsync_thrd
void adxm_delete_usrvsync_thrd(void) {
    while (adxm_usrvsync_exited == 0) {
        adxm_usrvsync_exit_request = 1;
        ChangeThreadPriority(adxm_usrvsync_thid, 1);
        WakeupThread(adxm_usrvsync_thid);
        ResumeThread(adxm_usrvsync_thid);
    }
    adxm_usrvsync_exited = 0;
    adxm_usrvsync_exit_request = 0;
    adxm_usrvsync_thid = 0;
}
