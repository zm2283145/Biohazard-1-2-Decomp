// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_ShutdownThrdEx.c */
/* CRI ADX on the PS2: ending the threads.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_main_init_prio adxm_main_prio_def
#define adxm_main_thid adxm_id_main
#define adxm_setup_count adxm_init_level
#define adxm_usridle_mode adxm_init_ex
#include "sdk/libkernl/eekernel.h"
#include "cri/adx_ps2.h"

extern int adxm_usridle_mode;
extern int adxm_setup_count;
extern volatile int adxm_main_thid;
extern int adxm_main_init_prio;

void adxm_ShutdownMwIdleThrd(void);
void adxm_ShutdownVsyncThrd(void);
void adxm_ShutdownFsThrd(void);
void adxm_ShutdownSafeThrd(void);
void adxm_ShutdownPreProcedure(void);
void adxm_delete_usridle_thrd(void);
void adxm_delete_usrvsync_thrd(void);

/* Counts one user of the threads less; with the last one, ends all six threads, gives the main thread its old
   priority back and ends the server manager. */
// src: DW4 src/cri/adxps2.c ADXM_ShutdownThrdEx
void ADXM_ShutdownThrdEx(void) {
    if (--adxm_setup_count == 0) {
        adxm_ShutdownPreProcedure();
        adxm_delete_usridle_thrd();
        adxm_ShutdownMwIdleThrd();
        adxm_ShutdownFsThrd();
        adxm_ShutdownVsyncThrd();
        adxm_delete_usrvsync_thrd();
        adxm_ShutdownSafeThrd();
        ChangeThreadPriority(adxm_main_thid, adxm_main_init_prio);
        SVM_SetCbLock(0, 0);
        SVM_SetCbUnlock(0, 0);
        adxm_usridle_mode = 0;
        SVM_Finish();
    }
}
