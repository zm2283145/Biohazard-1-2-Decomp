// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsStopTr.c */
/* CRI file system (CVFS): stopping a read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsStopTr_1_handle_error[32] = "cvFsStopTr #1:handle error";

char cvFsStopTr_2_vtbl_error[32] = "cvFsStopTr #2:vtbl error";

/* Stops a file's running read. */
// src: DW4 src/cri/cvfs.c cvFsStopTr
void cvFsStopTr(CvFsHandle *hdl) {
    if (hdl == 0) {
        cvFsError(cvFsStopTr_1_handle_error);
        return;
    }
    if (hdl->vtbl->stop_tr != 0) {
        hdl->vtbl->stop_tr(hdl->fd);
        return;
    }
    cvFsError(cvFsStopTr_2_vtbl_error);
}
