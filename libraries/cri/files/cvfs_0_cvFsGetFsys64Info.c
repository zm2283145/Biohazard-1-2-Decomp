// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetFsys64Info.c */
/* CRI file system (CVFS): 64-bit support of a file's device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsGetFsys64Info_1_handle_error[48] = "cvFsGetFsys64Info #1:handle error";

/* Asks a file's device about its 64-bit support; 0 when the device cannot tell. */
// src: DW4 src/cri/cvfs.c cvFsGetFsys64Info
int cvFsGetFsys64Info(CvFsHandle *hdl) {
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetFsys64Info_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        result = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FSYS64_INFO, 0, 0);
    }
    return result;
}
