// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsDelDev.c */
/* CRI file system (CVFS): removing a device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

char cvFsDelDev_1_illegal_device_name[40] = "cvFsDelDev #1:illegal device name";

/* Removes the first device whose name starts with devname. */
// src: DW4 src/cri/cvfs.c cvFsDelDev
void cvFsDelDev(const char *devname) {
    unsigned int len;
    unsigned int i;

    if (devname == 0) {
        cvFsError(cvFsDelDev_1_illegal_device_name);
        return;
    }
    len = strlen(devname);
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            cvfs_devices[i].name[0] = 0;
            return;
        }
    }
}
