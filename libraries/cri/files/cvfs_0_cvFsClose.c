// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsClose.c */
/* CRI file system (CVFS): closing a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsClose_1_handle_error[32] = "cvFsClose #1:handle error";

char cvFsClose_2_vtbl_error[24] = "cvFsClose #2:vtbl error";

/* Closes a file through its device and gives the handle back. */
// src: DW4 src/cri/cvfs.c cvFsClose
void cvFsClose(CvFsHandle *hdl) {
    if (hdl == 0) {
        cvFsError(cvFsClose_1_handle_error);
        return;
    }
    if (hdl->vtbl->close != 0) {
        hdl->vtbl->close(hdl->fd);
        releaseCvFsHn(hdl);
        return;
    }
    cvFsError(cvFsClose_2_vtbl_error);
}
