// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_EntryErrFunc.c */
/* CRI ADX player: the error function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#include "cri/cri_adxt.h"
#include "cri/adxerrs.h"

/* Registers the function errors go to. */
// src: DW4 src/cri/adxt.c ADXT_EntryErrFunc
void ADXT_EntryErrFunc(AdxtErrFunc func, void *obj) {
    ADXERR_EntryErrFunc(func, obj);
}
