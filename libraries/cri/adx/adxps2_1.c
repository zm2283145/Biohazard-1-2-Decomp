// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_1.c */
/* CRI ADX on the PS2: making the file system thread.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define _StartThread StartThread
#define adxm_fs_stack adxm_stack_fs
#define adxm_fs_thid adxm_id_fs
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_tprm adxm_save_tprm
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern AdxmThreadPrmEx adxm_tprm;
extern volatile int adxm_fs_thid;
char adxm_fs_stack[4096] = {0};
extern int adxm_main_init_prio;

void adxm_fs_proc(void *arg);

/* Creates the file system thread with a 0x1000-byte stack, starts it and gives it its own priority. */
// src: DW4 src/cri/adxps2.c adxm_SetupFsThrd
void adxm_SetupFsThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_fs_proc;
    param.stack = adxm_fs_stack;
    param.stackSize = 4096;
    param.initPriority = adxm_main_init_prio;
    param.gpReg = _gp;
    adxm_fs_thid = CreateThread(&param);
    adxm_fs_thid; /* match: the game reads the thread id once more here and does not use it */
    _StartThread(adxm_fs_thid, 0);
    ChangeThreadPriority(adxm_fs_thid, adxm_tprm.fsPrio);
}

#ifndef VERSION_F2
unsigned int __tbl_D_001F29F0_f1_0[2] __asm__("D_001F29F0") __attribute__((section(".data.D_001F29F0"))) = {
    0x00000000U, 0x00000000U,
};
#endif
