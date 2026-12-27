// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetNumTr64.c */
/* CRI file system (CVFS): bytes transferred, in 64 bits.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsGetNumTr64_1_handle_error[32] = "cvFsGetNumTr64 #1:handle error";

/* How much of the running read has arrived, in 64 bits, asked from the device in two halves. */
// src: DW4 src/cri/cvfs.c cvFsGetNumTr64
long long cvFsGetNumTr64(CvFsHandle *hdl) {
    long long ntr = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetNumTr64_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        ntr = ((long long)hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_NUM_TR64_HIGH, 0, 0) << 32)
            + (unsigned int)hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_NUM_TR64_LOW, 0, 0);
    }
    return ntr;
}
