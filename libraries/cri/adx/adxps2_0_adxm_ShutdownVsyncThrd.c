// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_ShutdownVsyncThrd.c */
/* CRI ADX on the PS2: ending the vertical sync thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_vsync_exit_request adxm_vsync_loop
#define adxm_vsync_exited adxm_vsync_exit
#include "sdk/libkernl/eekernel.h"

extern volatile int adxm_vsync_thid;
extern volatile long long adxm_vsync_exit_request;
extern volatile long long adxm_vsync_exited;

/* Ends the vertical sync thread: asks it to end, at a high priority and awake, until it has. */
// src: DW4 src/cri/adxps2.c adxm_ShutdownVsyncThrd
void adxm_ShutdownVsyncThrd(void) {
    while (adxm_vsync_exited == 0) {
        adxm_vsync_exit_request = 1;
        ChangeThreadPriority(adxm_vsync_thid, 1);
        WakeupThread(adxm_vsync_thid);
        ResumeThread(adxm_vsync_thid);
    }
    adxm_vsync_exited = 0;
    adxm_vsync_exit_request = 0;
    adxm_vsync_thid = 0;
}
