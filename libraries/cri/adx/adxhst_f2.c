// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxhst_f2.c */
/* CRI ADX on the PS2: calls passed on to the host PC file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxhst.c. */
#define ADXPS2_IsExistFcacheHost func_00131138
#include "cri/htci.h"

/* Whether the host file list has a file of this name. */
// src: DW4 src/cri/adxhst.c ADXPS2_IsExistFcacheHost
int ADXPS2_IsExistFcacheHost(const char *fname) {
    return htCiIsExistFcache(fname);
}
