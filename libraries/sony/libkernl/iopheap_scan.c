// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > iopheap_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopheap.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/sif.h"
#include "sdk/sifdev.h"
#define IH_SERVER 0x80000003

extern int _bind[];

extern sceSifClientData cd;

/* Binds the IOP heap server, retrying until it is registered; negative when the bind fails. */
// src: DW4 src/sony/libkernl/iopheap.c sceSifInitIopHeap
int sceSifInitIopHeap(void)  {
    int i;

    while (1) {
        if (sceSifBindRpc(&cd, IH_SERVER, 0) < 0) {
            return -1;
        }
        if (cd.serve != 0) {
            _bind[0] = 0;
            break;
        }
        i = 0x100000;
        while (i--)
            ;
    }
    return 0;
}

#ifndef VERSION_F2
int _bind[2] = {
    -1, 0,
};
#endif
