// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_ExecVint.c */
/* CRI ADX on the PS2: the vertical blank interrupt.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_fs_thid adxm_id_fs
#define adxm_setup_count adxm_init_level
#define adxm_usrvsync_thid adxm_id_usrvsync
#define adxm_vsync_busy adxm_vsyncproc_exec_flag
#include "cri/adx_ps2.h"

extern int adxm_setup_count;
extern volatile int adxm_vsync_busy;
extern volatile int adxm_fs_busy;
extern volatile int adxm_usrvsync_busy;
extern volatile int adxm_usrvsync_thid;
extern volatile int adxm_fs_thid;
extern volatile int adxt_vsync_cnt;
extern volatile int adxps2_exec_vint;
extern int (*adxm_old_cbf)(int arg);

int adxm_IsSetupThrdEx(void);
void adxm_iWakeupThread(int threadId);

long long adxm_vint_cnt = 0;

int (*adxm_old_cbf)(int arg) = 0;

unsigned int adxm_id_safe[2] = { 0 };

volatile int adxm_vsync_thid = 0;

int adxm_id_fs = 0;

unsigned int adxm_id_main[2] = { 0 };

unsigned int adxm_id_usridle[2] = { 0 };

unsigned int adxm_safe_loop[2] = { 0 };

unsigned int adxm_safe_exit[2] = { 0 };

unsigned int adxm_usrvsync_exit_request[2] = { 0 };

unsigned int adxm_usrvsync_exited[2] = { 0 };

unsigned int adxm_vsync_loop[2] = { 0 };

unsigned int adxm_vsync_exit[2] = { 0 };

unsigned int adxm_fs_exit_request[2] = { 0 };

unsigned int adxm_fs_exited[2] = { 0 };

unsigned int adxm_mwidle_loop[2] = { 0 };

unsigned int adxm_mwidle_exit[2] = { 0 };

unsigned int adxm_usridle_loop[2] = { 0 };

unsigned int adxm_usridle_exit[2] = { 0 };

unsigned int adxps2_server_busy[2] = { 0 };

/* The vertical blank interrupt: wakes the vertical sync, file system and user vertical sync threads that are not
   busy, runs the interrupt servers, and then calls the handler that was there before. */
// src: DW4 src/cri/adxps2.c ADXPS2_ExecVint
int ADXPS2_ExecVint(int arg) {
    adxt_vsync_cnt += 1;
    if (adxps2_exec_vint == 0) {
        adxps2_exec_vint = 1;
        if (adxm_setup_count > 0) {
            if (adxm_vsync_busy != 1) {
                adxm_iWakeupThread(adxm_vsync_thid);
            }
            if (adxm_fs_busy != 1) {
                adxm_iWakeupThread(adxm_fs_thid);
            }
            if (adxm_IsSetupThrdEx() == 1 && adxm_usrvsync_busy != 1) {
                adxm_iWakeupThread(adxm_usrvsync_thid);
            }
            adxm_vint_cnt += 1;
        }
        SVM_ExecSvrVint();
        adxps2_exec_vint = 0;
    }
    if (adxm_old_cbf != 0) {
        return adxm_old_cbf(arg);
    }
    return 0;
}
