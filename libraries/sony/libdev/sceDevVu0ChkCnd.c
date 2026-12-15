// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu0ChkCnd.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file): src/sce/libdev/sceDevVu0ChkCnd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceDevVu0ChkCnd conditionally_set_VU1_control_request_from_priority_status_candidate
#define sceDevVu0GetCnd classify_VU1_status_bits_in_priority_200_400_800_100_candidate

#include "sdk/libdev/libdev_internal.h"

// src: KFIV src/sce/libdev/sceDevVu0ChkCnd.c sceDevVu0ChkCnd
int sceDevVu0ChkCnd(void) {
    unsigned int s;
    int ret = 0;

    switch (sceDevVu0GetCnd()) {
    case 0:
    case 3:
        ret = 1;
        break;
    case 1:
    case 2:
        break;
    case 4:
        LIBDEV_CFC2(s, vi28);
        s |= 0x100;
        LIBDEV_CTC2(s, vi28);
        ret = 1;
        break;
    default:
        break;
    }
    return ret;
}
