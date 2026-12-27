// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsSetSctLen.c */
/* CRI file system (CVFS): setting the sector length.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsSetSctLen_3_handle_error[32] = "cvFsSetSctLen #3:handle error";

char cvFsSetSctLen_4_vtbl_error[32] = "cvFsSetSctLen #4:vtbl error";

/* Sets the sector length of a file. */
// src: DW4 src/cri/cvfs.c cvFsSetSctLen
void cvFsSetSctLen(CvFsHandle *hdl, int len) {
    if (hdl == 0) {
        cvFsError(cvFsSetSctLen_3_handle_error);
        return;
    }
    if (hdl->vtbl->set_sct_len != 0) {
        hdl->vtbl->set_sct_len(hdl->fd, len);
        return;
    }
    cvFsError(cvFsSetSctLen_4_vtbl_error);
}
