// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > filestub_0_scePowerOffHandler.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/filestub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"

#define FS_POWEROFF 27

typedef void (*scePowerOffFunc)(void *data);

typedef struct {
    scePowerOffFunc func;
    void *data;
} FsPowerOffData;

extern FsPowerOffData _sif_FsPoff_Data;

extern void *sceCbPoff_Gp;

extern int _fs_init;

int _sceFsWaitS(int cmd);

void _sceFsSigSema(void);

/* Sets the function the file server's power-off callback runs, with its argument, and returns the old one. The
   callback runs on another thread, so it also gets this thread's global pointer. */
// src: DW4 src/sony/libkernl/filestub.c scePowerOffHandler
scePowerOffFunc scePowerOffHandler(scePowerOffFunc func, void *data)  {
    FsPowerOffData *poff = &_sif_FsPoff_Data;
    scePowerOffFunc old;
    int enabled;
    _sceFsWaitS(FS_POWEROFF);
    if (_fs_init == 0) {
        sceFsInit();
    }
    enabled = DIntr();
    old = _sif_FsPoff_Data.func;
    poff->data = data;
    _sif_FsPoff_Data.func = func;
    /* match: the compiler cannot store the global pointer register (no C form keeps the store before the branch) */
    __asm__("sw $28,%0" : : "m"(sceCbPoff_Gp));
    if (enabled) {
        EIntr();
    }
    _sceFsSigSema();
    return old;
}
