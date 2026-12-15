// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_IdleSvr.c */
/* CRI Sofdec server: the idle function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/adx_ps2.h"

int mwsfsvr_IsDecSvr(void);
int mwsfsvr_ExecServer(void *obj);

/* The idle function: runs the server when the library has its threads and the main function does not run it. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_IdleSvr
int mwsfsvr_IdleSvr(void *obj) {
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1 && mwsfsvr_IsDecSvr() != thrd) {
        result = mwsfsvr_ExecServer(obj);
    }
    return result;
}
