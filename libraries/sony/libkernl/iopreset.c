// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libkernl > iopreset.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopreset.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"
#define SIF_REG_SMFLAG 4
#define SIF_STAT_SIFINIT 0x10000
#define SIF_STAT_BOOTEND 0x40000
#define RESET_ARG_MAX 80

int sceSifResetIop(const char *arg, int mode);

char D_0021A820[16] = "rom0:UDNL ";

char D_0021A830[32] = "too long parameter '%s'\n";

// src: DW4 src/sony/libkernl/iopreset.c sceSifIsAliveIop
int sceSifIsAliveIop(void)  {
    if (sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_SIFINIT) {
        return 1;
    }
    return 0;
}

// src: DW4 src/sony/libkernl/iopreset.c sceSifSyncIop
int sceSifSyncIop(void)  {
    if (!(sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_BOOTEND)) {
        return 0;
    }
    sceResetttyinit();
    sceSifExecNotifyHandler(1, (void *)1);
    sceSifExecNotifyHandler(0, (void *)1);
    return 1;
}

extern char D_0021A820[];

extern char D_0021A830[];

// src: DW4 src/sony/libkernl/iopreset.c sceSifRebootIop
int sceSifRebootIop(const char *arg)  {
    char param[RESET_ARG_MAX];
    const char *udnl = D_0021A820 /* "rom0:UDNL " */;
    const char *p;
    char *d;
    for (p = arg; *p; p++);
    /* "rom0:UDNL ", arg and the terminator must fit the reset argument */
    if ((unsigned int)(p + 11 - arg) > RESET_ARG_MAX) {
        scePrintf(D_0021A830 /* "too long parameter '%s'\n" */, arg);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = param;
    while (*udnl) *d++ = *udnl++;
    while (*arg) *d++ = *arg++;
    *d = 0;
    return sceSifResetIop(param, 0);
}
