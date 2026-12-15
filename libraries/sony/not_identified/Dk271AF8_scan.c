// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -fno-exceptions
/* BOTH GAMES | libraries > sony > not identified > Dk271AF8_scan.c */
/* Sony's device library (libdev): the error masks of the two VIFs.
   From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission):
   src/Dk271AF8.cpp. */
#include "sdk/common_2.h"

#define HWREG(a) (*(volatile u32 *)(a))

/* Sets which error reports VIF0 masks (ERR bits 0 to 2: the interrupt bit, tag mismatch, bad code); returns the
   value. */
// src: BOKURA src/Dk271AF8.cpp func_00272728
u32 write_combined_VIF0_error_control_fields_candidate(u32 mii, u32 me0, u32 me1) {
    u32 v = mii | (me0 << 1) | (me1 << 2);

    HWREG(0x10003820) = v;
    return v;
}

/* Sets which error reports VIF1 masks (ERR bits 0 to 2: the interrupt bit, tag mismatch, bad code); returns the
   value. */
// src: BOKURA src/Dk271AF8.cpp func_00272A58
u32 write_combined_VIF1_error_control_fields_candidate(u32 mii, u32 me0, u32 me1) {
    u32 v = mii | (me0 << 1) | (me1 << 2);

    HWREG(0x10003C20) = v;
    return v;
}
