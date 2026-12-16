// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SetupFsThrd.c */
/* CRI ADX on the PS2: the user vertical sync thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define _StartThread StartThread
/* likely: adxm_SetupUsrVsyncThrd (high; it starts adxm_usrvsync_proc) */
#define adxm_SetupUsrVsyncThrd create_start_and_prioritize_cri_worker_12abf8_candidate
#define adxm_stack_usrvsync adxm_fs_stack
#define adxm_usrvsync_thid adxm_id_usrvsync
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_tprm adxm_save_tprm
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_usrvsync_thid;
char adxm_stack_usrvsync[4096] = {0};
extern int adxm_main_init_prio;

void adxm_usrvsync_proc(void *arg);

/* Creates the user vertical sync thread with a 0x1000-byte stack, starts it and gives it its own priority. (DW4's
   adxm_SetupFsThrd has the same code for the file system thread.) */
// src: DW4 src/cri/adxps2.c adxm_SetupFsThrd
void adxm_SetupUsrVsyncThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_usrvsync_proc;
    param.stack = adxm_stack_usrvsync;
    param.stackSize = 4096;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_usrvsync_thid = CreateThread(&param);
    adxm_usrvsync_thid; /* match: the game reads the thread id once more here and does not use it */
    _StartThread(adxm_usrvsync_thid, 0);
    ChangeThreadPriority(adxm_usrvsync_thid, adxm_tprm.usrVsyncPrio);
}
