// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxhst.c */
/* CRI ADX on the PS2: calls passed on to the host PC file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxhst.c. */
#define ADXPS2_LoadFcacheHost ADXPS2_LoadFileListHst
#include "cri/adx_ps2.h"
#include "cri/adxerrs.h"
#include "cri/htci.h"

/* Passes an error of the file system on to the ADX error function. */
// src: DW4 src/cri/adxhst.c adxps2_err_host
void adxps2_err_host(void *obj, const char *msg, int code) {
    ADXERR_CallErrFunc1(msg);
}

/* Loads the file list, so that its files open without a search; returns its size. Without prm, drops the list. */
// src: DW4 src/cri/adxhst.c ADXPS2_LoadFcacheHost
int ADXPS2_LoadFcacheHost(AdxFcachePrm *prm) {
    int size;

    if (prm != 0) {
        size = htCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        size = htCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

/* Whether the host file list has a file of this name. */
// src: DW4 src/cri/adxhst.c ADXPS2_IsExistFcacheHost
int ADXPS2_IsExistFcacheHost(const char *fname) {
    return htCiIsExistFcache(fname);
}

/* Sets how host files are opened and their root folder; without prm, the defaults. */
// src: DW4 src/cri/adxhst.c ADXPS2_SetRdModeHost
void ADXPS2_SetRdModeHost(AdxHstFsPrm *prm) {
    if (prm != 0) {
        htCiSetOpenMode(prm->openmode);
        htCiSetRootDir(prm->rootdir);
        return;
    }
    htCiSetOpenMode(0);
    htCiSetRootDir(0);
}
