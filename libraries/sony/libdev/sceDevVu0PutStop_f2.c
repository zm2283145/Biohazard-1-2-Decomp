// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVu0PutStop_f2.c */
/* Sony's device library (libdev): whether VU0 stops on the D bit.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/sce/libdev/sceDevVu0PutStop.c. */
#define sceDevVu0PutStop func_00101F00
#include "sdk/libdev/libdev_internal.h"

/* Sets whether VU0 stops on the D bit (FBRST bit 2). */
// src: KFIV src/sce/libdev/sceDevVu0PutStop.c sceDevVu0PutStop
void sceDevVu0PutStop(int on) {
    unsigned int s;
    LIBDEV_CFC2(s, vi28);
    if (on == 1) {
        s |= 0x4;
    } else {
        s &= ~0x4;
    }
    LIBDEV_CTC2(s, vi28);
}
