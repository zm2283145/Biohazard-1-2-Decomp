// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsIsExistDevice.c */
/* CRI file system (CVFS): asking for a device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

/* 1 when a device with this name has been added. */
// src: DW4 src/cri/cvfs.c cvFsIsExistDevice
int cvFsIsExistDevice(const char *devname) {
    return getDevice(devname) != 0;
}
