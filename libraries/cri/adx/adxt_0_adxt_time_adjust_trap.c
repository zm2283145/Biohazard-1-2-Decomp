// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxt_0_adxt_time_adjust_trap.c */
/* CRI ADX player: counting corrections of the time.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define adxt_time_resync_cnt adxt_time_adjust_cnt
#endif

extern int adxt_time_resync_cnt;

#ifndef VERSION_F2
int adxt_time_resync_cnt = 0;
#endif

#ifdef VERSION_F2
int adxt_time_adjust_cnt = 0;
#endif

/* Counts a correction of the time, as a place for a breakpoint. */
// src: DW4 src/cri/adxt.c adxt_time_adjust_trap
void adxt_time_adjust_trap(void) {
    adxt_time_resync_cnt++;
}
