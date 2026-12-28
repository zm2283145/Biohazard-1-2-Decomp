// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SetupVsyncThrd.c */
/* CRI ADX on the PS2: the thread that runs at each vertical sync.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define _StartThread StartThread
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_tprm adxm_save_tprm
#ifdef VERSION_F2   /* File 2's names for these */
#define adxm_vsync_stack adxm_stack_vsync
#endif
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_vsync_thid;
char adxm_vsync_stack[4096] = {0};
extern int adxm_main_init_prio;

void adxm_vsync_proc(void *arg);

#ifndef VERSION_F2
unsigned int D_001F29E8[2] = {
    0x00000000U, 0x00000000U,
};
#endif

/* Creates the vertical sync thread with a 0x1000-byte stack, starts it and gives it its own priority. */
// src: DW4 src/cri/adxps2.c adxm_SetupVsyncThrd
void adxm_SetupVsyncThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_vsync_proc;
    param.stack = adxm_vsync_stack;
    param.stackSize = 4096;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_vsync_thid = CreateThread(&param);
    adxm_vsync_thid; /* match: the game reads the thread id once more here and does not use it */
    _StartThread(adxm_vsync_thid, 0);
    ChangeThreadPriority(adxm_vsync_thid, adxm_tprm.vsyncPrio);
}
