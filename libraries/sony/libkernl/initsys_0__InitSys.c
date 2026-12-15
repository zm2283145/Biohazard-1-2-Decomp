// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0__InitSys.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define TIMER_CLOCK_BUSCLK_256 2

void supplement_crt0(void);

void InitSystemCallTableAddress(void);

// src: DW4 src/sony/libkernl/initsys.c _InitSys
void _InitSys(void)  {
    supplement_crt0();
    InitSystemCallTableAddress();
    InitAlarm();
    InitTimer(TIMER_CLOCK_BUSCLK_256);
    StartTimerSystemTime();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
    sceSifInitRebootNotify();
}
