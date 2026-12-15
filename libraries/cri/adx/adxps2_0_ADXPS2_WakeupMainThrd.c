// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_WakeupMainThrd.c */
/* CRI ADX on the PS2: waking the main thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_main_thid adxm_id_main
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern volatile int adxm_vsync_waiting;
extern volatile int adxm_main_thid;

/* Wakes the main thread when it sleeps in ADXPS2_SleepMainThrd. */
// src: DW4 src/cri/adxps2.c ADXPS2_WakeupMainThrd
void ADXPS2_WakeupMainThrd(void) {
    struct ThreadParam info;
    if (adxm_vsync_waiting == 1) {
        ReferThreadStatus(adxm_main_thid, &info);
        if (info.status == THREAD_WAITING || info.status == THREAD_WAIT_SUSPENDED) {
            if (WakeupThread(adxm_main_thid) == adxm_main_thid) {
                adxm_vsync_waiting = 0;
            }
        }
    }
}
