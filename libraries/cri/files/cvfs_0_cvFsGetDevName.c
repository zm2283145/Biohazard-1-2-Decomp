// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetDevName.c */
/* CRI file system (CVFS): the name of a file's device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsGetDevName_1_vtbl_error[32] = "cvFsGetDevName #1:vtbl error";

/* The name of the device a file was opened on. */
// src: DW4 src/cri/cvfs.c cvFsGetDevName
char *cvFsGetDevName(CvFsHandle *hdl) {
    int i;

    if (hdl == 0) {
        cvFsError(cvFsGetDevName_1_vtbl_error);
        return 0;
    }
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].vtbl == hdl->vtbl) {
            break;
        }
    }
    /* @bug: a miss is not checked: it gives the name past the end of the table. */
    return cvfs_devices[i].name;
}
