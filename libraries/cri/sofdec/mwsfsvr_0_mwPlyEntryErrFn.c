// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwPlyEntryErrFn.c */
/* CRI Sofdec player: the function errors are reported to.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/adx_ps2.h"

/* Registers the function the player reports its errors to. */
// src: DW4 src/cri/mwsfsvr.c mwPlyEntryErrFn
void mwPlyEntryErrFn(void (*fn)(void *obj, const char *msg), void *obj) {
    ADXM_SetCbErr(fn, obj);
}
