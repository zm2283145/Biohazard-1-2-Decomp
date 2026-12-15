// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVu0PutDbf_f2.c */
/* Sony's device library (libdev): whether VU0 stops on the T bit.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/sce/libdev/sceDevVu0PutDbf.c. */
#define sceDevVu0PutDbf func_00101F30
#include "sdk/libdev/libdev_internal.h"

/* Sets whether VU0 stops on the T bit (FBRST bit 3). */
// src: KFIV src/sce/libdev/sceDevVu0PutDbf.c sceDevVu0PutDbf
void sceDevVu0PutDbf(int on) {
    unsigned int s;
    LIBDEV_CFC2(s, vi28);
    if (on == 1) {
        s |= 0x8;
    } else {
        s &= ~0x8;
    }
    LIBDEV_CTC2(s, vi28);
}
