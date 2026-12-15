// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SuspendThread.c */
/* CRI ADX on the PS2: suspending a thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#include "sdk/libkernl/eekernel.h"

/* Suspends a thread when it is not suspended. Returns what the kernel returns, 0 when there was nothing to do. */
// src: DW4 src/cri/adxps2.c adxm_SuspendThread
int adxm_SuspendThread(int threadId) {
    struct ThreadParam status;
    int result = 0;
    if (threadId != 0) {
        ReferThreadStatus(threadId, &status);
        if (status.status != THREAD_SUSPENDED && status.status != THREAD_WAIT_SUSPENDED) {
            result = SuspendThread(threadId);
        }
    }
    return result;
}
