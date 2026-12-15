// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* FILE 2 ONLY | libraries > cri > adx > adx_suht_f2.c */
/* CRI ADX on the PS2: setting up files on the host PC.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_suht.c. */
#include "cri/cri_cvfs_2.h"
#include "cri/htci_2.h"
#include "cri/htci_sub.h"
#include "cri/adx_ps2_2.h"

extern char D_002236C8[];

void adxps2_err_host(void* obj, int ecode);
void ADXPS2_SetupHostFs(ADXPS2_SPRM_HOST* sprmh) __asm__("ADXPS2_SetupHstFs");

/* Adds the host PC as device "HST", makes it the default one, and sets its open mode, root folder, 64-bit sizes and
   lock from sprmh, or the plain settings when that is 0. */
// src: SF3 src/anniversary/cri/libadxe/adx_suht.c ADXPS2_SetupHostFs
void ADXPS2_SetupHostFs(ADXPS2_SPRM_HOST* sprmh) {
    cvFsEntryErrFunc(adxps2_err_host, 0);

    cvFsAddDev(D_002236C8 /* "HST" */, &htCiGetInterface, 0);
    cvFsSetDefDev(D_002236C8 /* "HST" */);

    if (sprmh != NULL) {
        htCiSetOpenMode(sprmh->rdmode);
        htCiSetRootDir(sprmh->rtdir);

        if (*(int*)&sprmh->pad[0] == 0) {
            htCiSetFileSystem64(0);
        } else {
            htCiSetFileSystem64(1);
        }

        if (*(int*)&sprmh->pad[4] == 0) {
            htCiSetLockHost(0);
        } else {
            htCiSetLockHost(1);
        }
    } else {
        htCiSetOpenMode(0);
        htCiSetRootDir(NULL);
        htCiSetFileSystem64(0);
        htCiSetLockHost(0);
    }
}
