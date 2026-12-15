// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_MainSvr.c */
/* CRI Sofdec server: the main function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/adx_ps2.h"

int mwsfsvr_IsDecSvr(void);
int mwsfsvr_ExecVsync(void *obj);
int mwsfsvr_ExecServer(void *obj);

/* The main function: runs the server when it is set to; without threads, the vertical sync step as well. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_MainSvr
int mwsfsvr_MainSvr(void *obj) {
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1) {
        if (mwsfsvr_IsDecSvr() == thrd) {
            result = mwsfsvr_ExecServer(obj);
        }
    } else {
        mwsfsvr_ExecVsync(obj);
        result = mwsfsvr_ExecServer(obj);
    }
    return result;
}
