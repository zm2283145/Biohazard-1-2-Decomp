// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libdev > sceDevVu0PutStop_f1.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/sce/libdev/sceDevVu0PutStop.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceDevVu0PutStop set_or_clear_VU_control_vi28_bit_two_on_argument_equals_one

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
