// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > timer_port.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/timer.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "libc/string_3.h"

typedef unsigned long u_long;

// src: DW4 src/sony/libkernl/timer.c sceTimerFreq2BusClock
u_long sceTimerFreq2BusClock(float freq) __asm__("TimerFreq2BusClock");

u_long sceTimerFreq2BusClock(float freq)  {
    return 147456000.0f / freq;
}
