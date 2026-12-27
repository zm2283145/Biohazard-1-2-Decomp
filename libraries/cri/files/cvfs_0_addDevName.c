// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_addDevName.c */
/* CRI file system (CVFS): putting the device name in front of a file name.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/stdio_2.h"
#include "cri/string_2.h"

char percent_s_colon_percent_s[8] = "%s:%s";

/* Makes "device:file" of fname, where the device needs its name there; without a device name the default device's
   is used. */
// src: DW4 src/cri/cvfs.c addDevName
void addDevName(char *devname, char *fname) {
    if (devname == 0) {
        devname = cvFsGetDefDev();
    }
    if (isNeedDevName(devname) == 1) {
        strcpy(cvfs_path_work, fname);
        sprintf(fname, percent_s_colon_percent_s, devname, cvfs_path_work);
    }
}
