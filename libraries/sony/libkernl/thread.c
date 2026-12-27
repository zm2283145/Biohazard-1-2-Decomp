// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > thread.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define sceTimerUSec2BusClock TimerUSec2BusClock
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

typedef unsigned int u_int;

#define STATUS_EIE 0x10000
#define DELAY_ERROR_INTERRUPTS_DISABLED 0x80008008
#define DELAY_ERROR_NO_SEMAPHORE 0x80008003

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);

char D_0021A5C0[16] = "DelayThread";

// src: DW4 src/sony/libkernl/thread.c DelayThread
int DelayThread(u_int usec)  {
    struct SemaParam param;
    u_int stat;
    int sema;
    int ret;
    __asm__ volatile("mfc0 %0, $12" : "=r"(stat));
    if (!(stat & STATUS_EIE)) return DELAY_ERROR_INTERRUPTS_DISABLED;
    param.maxCount = 1;
    param.option = (u_int)D_0021A5C0 /* "DelayThread" */;
    param.initCount = 0;
    sema = CreateSema(&param);
    if (sema < 0) return DELAY_ERROR_NO_SEMAPHORE;
    ret = SetTimerAlarm(sceTimerUSec2BusClock(0, usec), _DelayThreadHandler, (void *)sema);
    if (ret < 0) {
        DeleteSema(sema);
        return ret;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return 0;
}

// src: DW4 src/sony/libkernl/thread.c _DelayThreadHandler
int _DelayThreadHandler(int id, int scheduled, int actual, void *sema)  {
    iSignalSema((int)sema);
    __asm__("sync");
    __asm__("ei");
    return 0;
}
