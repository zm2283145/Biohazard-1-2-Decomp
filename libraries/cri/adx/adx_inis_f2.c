// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* FILE 2 ONLY | libraries > cri > adx > adx_inis_f2.c */
/* CRI ADX: the work of its main thread.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_inis.c. */
#include "cri/lsc_2.h"

/* Runs one step of the LSC part, which plays files one after the other. Always 0. */
// src: SF3 src/anniversary/cri/libadxe/adx_inis.c adxt_exec_main_thrd
Sint32 adxt_exec_main_thrd(void* object) {
    LSC_ExecServer();
    return 0;
}
