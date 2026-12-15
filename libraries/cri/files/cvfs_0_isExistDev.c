// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_isExistDev.c */
/* CRI file system (CVFS): testing a device name.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* 1 when an added device's name starts with the len characters of devname. */
// src: DW4 src/cri/cvfs.c isExistDev
int isExistDev(const char *devname, int len) {
    int i;

    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            return 1;
        }
    }
    return 0;
}
