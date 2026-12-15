// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* FILE 2 ONLY | libraries > cri > adx > adx_tlk_f2.c */
/* CRI ADX player: counting corrections of the time.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_tlk.c. */
#include "cri/adx_amp.h"

extern Sint32 adxt_time_adjust_cnt;

/* Counts a correction of the playing time. */
// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c adxt_time_adjust_trap
void adxt_time_adjust_trap(void) {
    adxt_time_adjust_cnt += 1;
}
