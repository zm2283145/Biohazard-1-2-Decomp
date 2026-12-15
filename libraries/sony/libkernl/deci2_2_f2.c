// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > deci2_2_f2.c */
/* Sony's kernel library (libkernl): locking a debug link socket.
   From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/deci2.c. */
#include "sdk/libkernl/libkernl_internal_2.h"

/* Locks a debug link socket (the Ex form). */
// src: ICO sce/libkernl/deci2.c sceDeci2ExLock
void sceDeci2ExLock(int s) {
    int args[4];
    args[0] = s;
    Deci2Call(-8, args);
}

/* Unlocks a debug link socket (the Ex form). */
// src: ICO sce/libkernl/deci2.c sceDeci2ExUnLock
void sceDeci2ExUnLock(int s) {
    int args[4];
    args[0] = s;
    Deci2Call(-9, args);
}
