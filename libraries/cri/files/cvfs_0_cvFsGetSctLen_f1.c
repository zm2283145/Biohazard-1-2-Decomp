// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > files > cvfs_0_cvFsGetSctLen_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_cvfs.h"

char cvFsGetSctLen_1_handle_error[32] = "cvFsGetSctLen #1:handle error";

char cvFsGetSctLen_2_vtbl_error[32] = "cvFsGetSctLen #2:vtbl error";

/* Asks the file's device for its sector length; 0 without a handle or when the device has no such function. */
// src: DW4 src/cri/cvfs.c cvFsGetSctLen
int cvFsGetSctLen(CvFsHandle *hdl)  {
    int len = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetSctLen_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->get_sct_len != 0) {
        len = hdl->vtbl->get_sct_len(hdl->fd);
    } else {
        cvFsError(cvFsGetSctLen_2_vtbl_error);
    }
    return len;
}
