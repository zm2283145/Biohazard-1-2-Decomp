// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu0ChkIdle.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in the LICENSE of this library's folder): src/game/libdev/sceDevVu0ChkIdle.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define sceDevVu0ChkIdle func_00102350
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

// src: KFIV src/game/libdev/sceDevVu0ChkIdle.c sceDevVu0ChkIdle
int sceDevVu0ChkIdle(void) {
    u32 status;

    LIBDEV_CFC2(status, vi29);
    if ((status & VU_STAT_VU0_MASK) == VU_STAT_VU0_RUNNING) {
        return TRUE;
    }
    if ((status & VU_STAT_VU1_MASK) == VU_STAT_VU1_RUNNING) {
        return TRUE;
    }
    return FALSE;
}
