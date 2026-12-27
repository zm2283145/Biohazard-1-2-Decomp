// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetMaxByteRate.c */
/* CRI file system (CVFS): the reading speed of a file's device.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsGetMaxByteRate_1_handle_error[40] = "cvFsGetMaxByteRate #1:handle error";

char cvFsGetMaxByteRate_2_vtbl_error[40] = "cvFsGetMaxByteRate #2:vtbl error";

/* The highest byte rate of a file's device; 0 on an error. */
// src: DW4 src/cri/cvfs.c cvFsGetMaxByteRate
int cvFsGetMaxByteRate(CvFsHandle *hdl) {
    if (hdl == 0) {
        cvFsError(cvFsGetMaxByteRate_1_handle_error);
    } else if (hdl->vtbl->get_max_byte_rate != 0) {
        return hdl->vtbl->get_max_byte_rate(hdl->fd);
    } else {
        cvFsError(cvFsGetMaxByteRate_2_vtbl_error);
    }
    return 0;
}
