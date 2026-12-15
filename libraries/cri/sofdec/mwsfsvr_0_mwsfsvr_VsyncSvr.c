// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_VsyncSvr.c */
/* CRI Sofdec server: the vertical sync function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/adx_ps2.h"

int mwsfsvr_ExecVsync(void *obj);

/* The vertical sync function: runs the vertical sync step when the library has its threads. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_VsyncSvr
int mwsfsvr_VsyncSvr(void *obj) {
    int result = 0;

    if (ADXM_IsSetupThrd() == 1) {
        result = mwsfsvr_ExecVsync(obj);
    }
    return result;
}
