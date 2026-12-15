// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_ShutdownSafeThrd.c */
/* CRI ADX on the PS2: ending the safe thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_safe_exit_request adxm_safe_loop
#define adxm_safe_exited adxm_safe_exit
#define adxm_safe_thid adxm_id_safe
#include "sdk/libkernl/eekernel.h"

extern volatile int adxm_safe_thid;
extern volatile long long adxm_safe_exit_request;
extern volatile long long adxm_safe_exited;

/* Ends the safe thread: asks it to end, at a high priority and awake, until it has. */
// src: DW4 src/cri/adxps2.c adxm_ShutdownSafeThrd
void adxm_ShutdownSafeThrd(void) {
    while (adxm_safe_exited == 0) {
        adxm_safe_exit_request = 1;
        ChangeThreadPriority(adxm_safe_thid, 1);
        WakeupThread(adxm_safe_thid);
        ResumeThread(adxm_safe_thid);
    }
    adxm_safe_exited = 0;
    adxm_safe_exit_request = 0;
    adxm_safe_thid = 0;
}
