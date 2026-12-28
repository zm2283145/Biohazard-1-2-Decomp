// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > adxdvd.c */
/* CRI ADX on the PS2: setting up the DVD file system.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c. */
#define ADXPS2_IsExistFileDvd ADXPS2_IsExistFcacheDvd
#define ADXPS2_LoadFcacheDvd ADXPS2_LoadFileListDvd
#include "cri/adx_ps2.h"
#include "cri/adxerrs.h"
#include "cri/dvci.h"

extern int adxt_vsync_svr_flag;

/* CRI's version strings; reading them as volatile keeps them in the program. */
extern volatile char adxps2_rt_ver0[12];
extern volatile char adxps2_rt_ver1;
extern volatile char adxps2_rt_ver2;
extern volatile char adxps2_rt_ver3;
extern volatile char adxps2_rt_ver4;
extern volatile char adxps2_rt_ver5[29];
extern char D_0021CAC0[]; /* "CDV" */

/* Passes an error of the file system on to the ADX error function. */
// src: DW4 src/cri/adxdvd.c adxps2_err_dvd
void adxps2_err_dvd(void *obj, const char *msg, int code) {
    ADXERR_CallErrFunc1(msg);
}

/* Registers the DVD file system as the default device and sets how it reads. */
// src: SF3 src/anniversary/cri/libadxe/adx_sudv.c ADXPS2_SetupDvdFs
void ADXPS2_SetupDvdFs(AdxDvdFsPrm *prm) {
    adxps2_rt_ver0;
    adxps2_rt_ver1;
    adxps2_rt_ver2;
    adxps2_rt_ver3;
    adxps2_rt_ver4;
    adxps2_rt_ver5;

    cvFsEntryErrFunc(adxps2_err_dvd, 0);
    cvFsAddDev(D_0021CAC0, dvCiGetInterface, 0);
    cvFsSetDefDev(D_0021CAC0);

    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
    } else {
        dvCiSetRdMode(0, 0, 0, 0);
        dvCiSetRootDir(0);
    }
}

/* Loads the file list, so that its files open without a search; returns its size. Without prm, drops the list. */
// src: DW4 src/cri/adxdvd.c ADXPS2_LoadFcacheDvd
int ADXPS2_LoadFcacheDvd(AdxFcachePrm *prm) {
    int size = 0;

    if (prm != 0) {
        size = dvCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

/* As above, with the file list already in memory. */
// src: DW4 src/cri/adxdvd.c ADXPS2_LoadFcacheDvdMem
int ADXPS2_LoadFcacheDvdMem(AdxFcachePrm *prm, char *list, int listlen) {
    int size = 0;

    if (prm != 0) {
        size = dvCiSetFcache(list, listlen, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

/* Sets how the DVD is read and the root folder; without prm, the defaults. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetRdModeDvd
void ADXPS2_SetRdModeDvd(AdxDvdFsPrm *prm) {
    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
        return;
    }
    dvCiSetRdMode(0, 0, 0, 0);
    dvCiSetRootDir(0);
}

/* Whether a file is in the loaded file list. */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int ADXPS2_IsExistFileDvd(const char *fname) {
    return dvCiIsExistFcache(fname);
}

/* Chooses the layer of a two-layer disc. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void ADXPS2_SetDvdLayer(unsigned int layer) {
    dvCiSetDvdLayer(layer);
}

/* The chosen layer of a two-layer disc. */
// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int ADXPS2_GetDvdLayer(void) {
    return dvCiGetDvdLayer();
}

/* Moves the drive to a sector. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SeekDvd
int ADXPS2_SeekDvd(int lsn) {
    return dvCiSetSeekPos(lsn);
}

/* Switches the vertical blank server. (DW4's function with the same code sets its read mode switch.) */
// src: DW4 src/cri/adxdvd.c ADXT_SetSrdRmodeSw
void ADXT_ConfigVsyncSvr(int sw) {
    adxt_vsync_svr_flag = sw;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

volatile char adxps2_rt_ver5[29] = " Build:Jul 28 2003 17:49:59\n";

char D_0021CAC0[16] =
    "CDV\0\0\0\0\0"
    "HST";

#ifdef VERSION_F2
unsigned int __tbl_adxps2_rt_ver0_f2_0[4] __asm__("adxps2_rt_ver0") __attribute__((section(".data.adxps2_rt_ver0"))) = {
    0x5844410AU, 0x20205452U, 0x2E726556U, 0x30303832U,
};
#else
unsigned int __tbl_adxps2_rt_ver0_f1_0[4] __asm__("adxps2_rt_ver0") __attribute__((section(".data.adxps2_rt_ver0"))) = {
    0x5844410AU, 0x20205452U, 0x2E726556U, 0x30303832U,
};
#endif
