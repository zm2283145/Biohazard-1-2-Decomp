// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetFileSizeByHndl.c */
/* CRI file system (CVFS): the size of an open file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsGetFileSizeByHndl_1_illegal_file_handle[48] = "cvFsGetFileSizeByHndl #1:illegal file handle";

/* The size of an open file: -1 without a handle, 0x7FFFFFFF when the device cannot tell. */
// src: DW4 src/cri/cvfs.c cvFsGetFileSizeByHndl
int cvFsGetFileSizeByHndl(CvFsHandle *hdl) {
    int size;

    if (hdl == 0) {
        cvFsError(cvFsGetFileSizeByHndl_1_illegal_file_handle);
        return -1;
    }
    size = 0x7FFFFFFF;
    if (hdl->vtbl->opt_fn1 != 0) {
        size = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FILE_SIZE_BY_HNDL, 0, 0);
    }
    return size;
}
