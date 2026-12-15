// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_getDefDev.c */
/* CRI file system (CVFS): copying the default device's name.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Copies the default device's name to devname, which is left empty when none is set. */
// src: DW4 src/cri/cvfs.c getDefDev
void getDefDev(char *devname) {
    unsigned int len = strlen(cvfs_defdev);

    if (cvfs_defdev[0] == 0) {
        devname[0] = 0;
        return;
    }
    memcpy(devname, cvfs_defdev, len + 1);
}
