// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_adxm_ShutdownPreProcedure.c */
/* CRI ADX on the PS2: asking the threads to end.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c. */
#define adxm_mwidle_exit_request adxm_mwidle_loop
#define adxm_safe_exit_request adxm_safe_loop
#define adxm_usridle_exit_request adxm_usridle_loop
#define adxm_vsync_exit_request adxm_vsync_loop

extern volatile long long adxm_safe_exit_request;
extern volatile long long adxm_usrvsync_exit_request;
extern volatile long long adxm_vsync_exit_request;
extern volatile long long adxm_fs_exit_request;
extern volatile long long adxm_mwidle_exit_request;
extern volatile long long adxm_usridle_exit_request;

/* Asks all six CRI threads to end. */
// src: DW4 src/cri/adxps2.c adxm_ShutdownPreProcedure
void adxm_ShutdownPreProcedure(void) {
    adxm_safe_exit_request = 1;
    adxm_usrvsync_exit_request = 1;
    adxm_vsync_exit_request = 1;
    adxm_fs_exit_request = 1;
    adxm_mwidle_exit_request = 1;
    adxm_usridle_exit_request = 1;
}
