// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsAddDev.c */
/* CRI file system (CVFS): adding a device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

const char cvFsAddDev_1_illegal_device_name[] = "cvFsAddDev #1:illegal device name";
const char cvFsAddDev_2_illegal_I_F_func_name[] = "cvFsAddDev #2:illegal I/F func name";
const char cvFsAddDev_3_failed_added_a_device[] = "cvFsAddDev #3:failed added a device";

/* Adds a device by name with the function that gives its table, and passes its errors on to the user's error
   function. */
// src: DW4 src/cri/cvfs.c cvFsAddDev
void cvFsAddDev(char *devname, CvFsVtbl *(*get_if)(void), void *prm) {
    extern char *volatile cvfs_build;
    CvFsVtbl *vtbl;

    /* The read keeps the build text in the program. */
    (void)cvfs_build;
    if (devname == 0) {
        cvFsError(cvFsAddDev_1_illegal_device_name);
        return;
    }
    if (get_if == 0) {
        cvFsError(cvFsAddDev_2_illegal_I_F_func_name);
        return;
    }
    vtbl = addDevice(devname, get_if);
    if (vtbl == 0) {
        cvFsError(cvFsAddDev_3_failed_added_a_device);
        return;
    }
    if (vtbl->entry_err_func != 0) {
        vtbl->entry_err_func(cvFsCallUsrErrFn, 0);
    }
}

