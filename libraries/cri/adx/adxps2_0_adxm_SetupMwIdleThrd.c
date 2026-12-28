// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_SetupMwIdleThrd.c */
/* CRI ADX on the PS2: the two idle threads.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define _StartThread StartThread
/* likely: adxm_SetupUsrIdleThrd (high; adxm_SetupMwIdleThrd's code for adxm_usridle_thrd) */
#define adxm_SetupUsrIdleThrd create_start_prioritize_cri_worker_12af60_return_other_worker_id_candidate
#define adxm_stack_usridle D_001F82F0
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_mwidle_thid adxm_id_mwidle
#define adxm_mwidle_thrd adxm_mwidle_proc
#define adxm_tprm adxm_save_tprm
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_mwidle_thid;
char adxm_mwidle_stack[8192] = {0};
extern int adxm_main_init_prio;
char adxm_stack_usridle[8192] = {0};
extern volatile int adxm_id_usridle;

int adxm_SuspendThread(int threadId);
void adxm_mwidle_thrd(void *arg);
void adxm_usridle_thrd(void *arg);

int adxm_main_prio_def = 0;

unsigned int adxm_cur_prio[2] = { 0 };

/* Creates the middleware idle thread with a 0x2000-byte stack, starts it, gives it its own priority and suspends it. */
// src: DW4 src/cri/adxps2.c adxm_SetupMwIdleThrd
void adxm_SetupMwIdleThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_mwidle_thrd;
    param.stack = adxm_mwidle_stack;
    param.stackSize = 8192;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_mwidle_thid = CreateThread(&param);
    adxm_mwidle_thid; /* match: the game reads the thread id once more here and does not use it */
    _StartThread(adxm_mwidle_thid, 0);
    ChangeThreadPriority(adxm_mwidle_thid, adxm_tprm.mwIdlePrio);
    adxm_SuspendThread(adxm_mwidle_thid);
    adxm_mwidle_thid; /* match: as above */
}

/* As adxm_SetupMwIdleThrd, for the user idle thread. */
void adxm_SetupUsrIdleThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_usridle_thrd;
    param.stack = adxm_stack_usridle;
    param.stackSize = 8192;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_id_usridle = CreateThread(&param);
    adxm_id_usridle; /* match: as above */
    _StartThread(adxm_id_usridle, 0);
    ChangeThreadPriority(adxm_id_usridle, adxm_tprm.usrIdlePrio);
    adxm_SuspendThread(adxm_id_usridle);
    adxm_mwidle_thid; /* match: as above; the game reads the middleware idle thread's id here, not this one's */
}
