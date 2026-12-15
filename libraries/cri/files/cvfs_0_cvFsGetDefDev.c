// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetDefDev.c */
/* CRI file system (CVFS): the default device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

/* The default device's name, empty when none is set. */
// src: DW4 src/cri/cvfs.c cvFsGetDefDev
char *cvFsGetDefDev(void) {
    return cvfs_defdev;
}
