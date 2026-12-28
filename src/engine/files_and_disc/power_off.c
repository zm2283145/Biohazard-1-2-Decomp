/* BOTH GAMES | engine > files and disc > power_off.c */
/* Turning the console off safely: when the power button is pressed, a thread closes the hard disk's files and then
   powers off. Start with ps2HddPowerOffSet. */
#include "sce.h"
#include "kernel.h"

void ps2HddPowerOffSet(void);
void PowerOffThread(void *arg);
void PowerOffHandler(void *sema);
extern char gPfsDevice[];       /* "pfs:" */
extern char gDev9xDevice[];       /* "dev9x:" */
extern char gDiscDevice[];       /* "cdrom0:" */
extern s32 gPowerOffStatus;
void Movie_StopAndSilence(void);
s32 sceCdPowerOff(s32 *status);
extern u8 gPowerOffStack[0x2000];    /* the thread's stack */
extern s32 gPowerOffSema;          /* its semaphore */
extern s32 gPowerOffThread;          /* the thread */
extern s32 _gp;
void *sceCdPOffCallback(void (*func)(void *), void *data);
void *scePowerOffHandler(void (*func)(void *), void *data);

/* The US and PAL games wait for the power button through the HDD library's handler instead of the CD/DVD library's. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define SET_POWER_OFF_HANDLER scePowerOffHandler
#else
#define SET_POWER_OFF_HANDLER sceCdPOffCallback
#endif

#ifdef VERSION_F2
char D_0023DFA0[16] = "hdd:\0\0\0\0"
                      "dev9x:";
#else
char gDev9xDevice[16] = "dev9x:\0\0"
                        "cdrom0:";
#endif

s32 gPowerOffThread = -1;

s32 gPowerOffSema = -1;

/* Starts the thread that waits for the console's power-off (PowerOffThread, woken through the semaphore by the
   CD/DVD library's power-off callback).
   Both games. */
void ps2HddPowerOffSet(void) {
    struct SemaParam sp;
    struct ThreadParam tp;

    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    gPowerOffSema = CreateSema(&sp);
    ChangeThreadPriority(GetThreadId(), 2);
    tp.stackSize = 0x2000;
    tp.gpReg = &_gp;
    tp.entry = PowerOffThread;
    tp.stack = gPowerOffStack;
    tp.initPriority = 1;
    gPowerOffThread = CreateThread(&tp);
    StartThread(gPowerOffThread, (void *)gPowerOffSema);
    SET_POWER_OFF_HANDLER(PowerOffHandler, (void *)gPowerOffSema);
}

#if defined(VERSION_F2) || defined(VERSION_F1_US)
void Movie_StopAndSilence(void);        /* GAME.BIN */
extern char D_0023DF98[], D_0023DFA0[], D_0023DFB8[];
extern s32 D_0024ADD4;         /* File 2: the power-off request's drive status */
#ifdef VERSION_F2_PAL
extern s32 gPowerOffRequested;
#endif

/* Once woken: closes the files on the HDD and switches the expansion bay off through its driver (with no HDD,
   directly), then switches the console off through the CD/DVD drive.
   File 2, and File 1 in the US. */
void PowerOffThread(void *sema) {
    WaitSema((s32)sema);
#ifdef VERSION_F2_PAL
    gPowerOffRequested = 1;
#else
    Movie_StopAndSilence();
#endif
    if (sceSifSearchModuleByName(D_0023DF98) >= 0) {
        D_0024ADD4 = sceDevctl(D_0023DFA0, 0x4807, NULL, 0, NULL, 0);
        switch (D_0024ADD4) {
        case 3:
            while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
            }
            break;
        default:
            sceDevctl(gPfsDevice, 0x5003, NULL, 0, NULL, 0);
            while (sceDevctl(D_0023DFA0, 0x4806, NULL, 0, NULL, 0) < 0) {
            }
            break;
        }
    } else {
        while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
        }
    }
    while (sceDevctl(D_0023DFB8, 0x4328, NULL, 0, NULL, 0) < 0) {
    }
    while (sceDevctl(D_0023DFB8, 0x4323, NULL, 0, NULL, 0) < 0) {
    }
    for (;;) {
    }
}
#else
/* Once woken: closes the files on the HDD, switches the expansion bay off and then the console.
   File 1 only. */
void PowerOffThread(void *sema) {
    WaitSema((s32)sema);
    Movie_StopAndSilence();
    sceDevctl(gPfsDevice, 0x5003, NULL, 0, NULL, 0);
    while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
    }
    while (sceDevctl(gDiscDevice, 0x4328, NULL, 0, NULL, 0) < 0) {
    }
    while (!sceCdPowerOff(&gPowerOffStatus) || gPowerOffStatus != 0) {
    }
    for (;;) {
    }
}
#endif

/* The CD/DVD library's power-off callback: wakes the thread.
   Both games. */
void PowerOffHandler(void *sema) {
    iSignalSema((s32)sema);
}

/* Ends the power-off thread and its semaphore, closes the HDD's file system and switches the expansion bay off.
   Both games. */
void end_power_off_thread(void) {
    if (gPowerOffThread >= 0) {
        sceCdPOffCallback(NULL, NULL);
        TerminateThread(gPowerOffThread);
        DeleteThread(gPowerOffThread);
        DeleteSema(gPowerOffSema);
        sceDevctl(gPfsDevice, 0x5003, NULL, 0, NULL, 0);
        while (sceDevctl(gDev9xDevice, 0x4402, NULL, 0, NULL, 0) < 0) {
        }
    }
}
