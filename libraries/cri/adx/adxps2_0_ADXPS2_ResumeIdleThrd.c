// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_ResumeIdleThrd.c */
/* CRI ADX on the PS2: letting the idle threads go on.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_mwidle_thid adxm_id_mwidle
#define adxm_usridle_thid adxm_id_usridle
#include "cri/adx_ps2.h"

extern volatile int adxm_mwidle_thid;
extern volatile int adxm_usridle_thid;

void adxm_WakeupThread(int threadId);
int adxm_ResumeThread(int threadId);
int adxm_IsSetupThrdEx(void);

/* Lets the middleware idle thread go on after the vertical sync thread suspended it, and the user idle thread when
   there is one. */
// src: DW4 src/cri/adxps2.c ADXPS2_ResumeIdleThrd
void ADXPS2_ResumeIdleThrd(void) {
    if (adxm_ResumeThread(adxm_mwidle_thid) == adxm_mwidle_thid) {
        adxm_WakeupThread(adxm_mwidle_thid);
    }
    if (adxm_IsSetupThrdEx() == 1 && adxm_ResumeThread(adxm_usridle_thid) == adxm_usridle_thid) {
        adxm_WakeupThread(adxm_usridle_thid);
    }
}
