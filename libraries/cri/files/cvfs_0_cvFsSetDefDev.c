// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsSetDefDev.c */
/* CRI file system (CVFS): setting the default device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

char cvFsSetDefDev_1_illegal_device_name[40] = "cvFsSetDefDev #1:illegal device name";

char cvFsSetDefDev_2_unknown_device_name[40] = "cvFsSetDefDev #2:unknown device name";

/* Makes an added device the default one; an empty name leaves none. The name is put in capitals in the caller's
   buffer. */
// src: DW4 src/cri/cvfs.c cvFsSetDefDev
void cvFsSetDefDev(char *devname) {
    int len;

    if (devname == 0) {
        cvFsError(cvFsSetDefDev_1_illegal_device_name);
        return;
    }
    len = strlen(devname);
    if (len == 0) {
        cvfs_defdev[0] = 0;
        return;
    }
    toUpperStr(devname);
    if (isExistDev(devname, len) == 1) {
        memcpy(cvfs_defdev, devname, len + 1);
        return;
    }
    cvFsError(cvFsSetDefDev_2_unknown_device_name);
}

