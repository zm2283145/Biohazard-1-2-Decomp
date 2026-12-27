// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > cri > files > cvfs_0_cvFsReqWr_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/cri_cvfs.h"

char cvFsReqWr_1_handle_error[32] = "cvFsReqWr #1:handle error";

char cvFsReqWr_2_vtbl_error[24] = "cvFsReqWr #2:vtbl error";

/* Asks the file's device to write sectors from a buffer; 0 without a handle or when the device cannot write. */
// src: DW4 src/cri/cvfs.c cvFsReqWr
int cvFsReqWr(CvFsHandle *hdl, int nsct, void *buf)  {
    int nreq = 0;

    if (hdl == 0) {
        cvFsError(cvFsReqWr_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->req_wr != 0) {
        nreq = hdl->vtbl->req_wr(hdl->fd, nsct, buf);
    } else {
        cvFsError(cvFsReqWr_2_vtbl_error);
    }
    return nreq;
}
