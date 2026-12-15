// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_iWakeupThread.c */
/* CRI ADX on the PS2: waking a thread from an interrupt.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define iWakeupThread interrupt_wakeup_thread_or_defer_current_thread_candidate
#include "sdk/libkernl/eekernel.h"

/* Wakes a thread when it is waiting; for interrupt handlers. */
// src: DW4 src/cri/adxps2.c adxm_iWakeupThread
void adxm_iWakeupThread(int threadId) {
    struct ThreadParam status;
    if (threadId != 0) {
        iReferThreadStatus(threadId, &status);
        if (status.status == THREAD_WAITING || status.status == THREAD_WAIT_SUSPENDED) {
            iWakeupThread(threadId);
        }
    }
}
