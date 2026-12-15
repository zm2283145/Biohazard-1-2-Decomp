// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetFileSizeEx64.c */
/* CRI file system (CVFS): file size in 64 bits, with an argument for the device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

/* The size of a file in 64 bits, with an argument passed on to the device. */
// src: DW4 src/cri/cvfs.c cvFsGetFileSizeEx64
long long cvFsGetFileSizeEx64(const char *path, int arg) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    long long size;
    int high;

    /* @bug: looks the device up before getDevName has set devname. */
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        return 0;
    }
    getDevName(devname, fname, path);
    size = 0;
    if (vtbl->opt_fn1 != 0) {
        high = vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE_EX64_HIGH, fname, arg);
        size = ((long long)high << 32)
             + (unsigned int)vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE_EX64_LOW, fname, arg);
    }
    return size;
}
