// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_variousProc.c */
/* CRI file system (CVFS): choosing the device for a path.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* The function table of the device a split path names. Without a device name, or with an unknown one, the default
   device's is used, in the second case with the whole path as file name; 0 when there is none. */
// src: DW4 src/cri/cvfs.c variousProc
CvFsVtbl *variousProc(char *devname, char *fname, const char *path) {
    CvFsVtbl *vtbl;

    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            return 0;
        }
    }
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        getDefDev(devname);
        vtbl = getDevice(devname);
        if (vtbl == 0) {
            return 0;
        }
        strcpy(fname, path);
    }
    return vtbl;
}

