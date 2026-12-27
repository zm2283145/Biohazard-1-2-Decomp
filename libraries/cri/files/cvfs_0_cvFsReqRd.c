// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsReqRd.c */
/* CRI file system (CVFS): asking for data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsReqRd_1_handle_error[32] = "cvFsReqRd #1:handle error";

char cvFsReqRd_2_vtbl_error[24] = "cvFsReqRd #2:vtbl error";

/* Starts reading nsct sectors into buf; returns how many the device took on. */
// src: DW4 src/cri/cvfs.c cvFsReqRd
int cvFsReqRd(CvFsHandle *hdl, int nsct, void *buf) {
    int nreq;

    if (hdl == 0) {
        cvFsError(cvFsReqRd_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->req_rd != 0) {
        nreq = hdl->vtbl->req_rd(hdl->fd, nsct, buf);
    } else {
        nreq = 0;
        cvFsError(cvFsReqRd_2_vtbl_error);
    }
    return nreq;
}
