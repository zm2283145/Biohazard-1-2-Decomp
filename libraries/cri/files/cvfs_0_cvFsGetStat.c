// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsGetStat.c */
/* CRI file system (CVFS): the state of a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsGetStat_1_handle_error[32] = "cvFsGetStat #1:handle error";

char cvFsGetStat_2_vtbl_error[32] = "cvFsGetStat #2:vtbl error";

/* The state of a file (CVFS_STAT_*). */
// src: DW4 src/cri/cvfs.c cvFsGetStat
int cvFsGetStat(CvFsHandle *hdl) {
    int stat = CVFS_STAT_ERROR;

    if (hdl == 0) {
        cvFsError(cvFsGetStat_1_handle_error);
        return CVFS_STAT_ERROR;
    }
    if (hdl->vtbl->get_stat != 0) {
        stat = hdl->vtbl->get_stat(hdl->fd);
    } else {
        cvFsError(cvFsGetStat_2_vtbl_error);
    }
    return stat;
}
