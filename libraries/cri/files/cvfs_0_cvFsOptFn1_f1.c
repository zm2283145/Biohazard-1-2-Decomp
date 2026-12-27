// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > files > cvfs_0_cvFsOptFn1_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_cvfs.h"

char cvFsOptFn1_1_handle_error[32] = "cvFsOptFn1 #1:handle error";

char cvFsOptFn1_2_vtbl_error[32] = "cvFsOptFn1 #2:vtbl error";

/* Calls the device's first optional function for the file; 0 without a handle or when the device has none. */
// src: DW4 src/cri/cvfs.c cvFsOptFn1
int cvFsOptFn1(CvFsHandle *hdl, int code, int arg)  {
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsOptFn1_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        result = hdl->vtbl->opt_fn1(hdl->fd, code, arg);
    } else {
        cvFsError(cvFsOptFn1_2_vtbl_error);
    }
    return result;
}
