// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsOpen.c */
/* CRI file system (CVFS): opening a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsOpen_1_illegal_file_name[32] = "cvFsOpen #1:illegal file name";

char cvFsOpen_3_failed_handle_alloced[72] =
    "cvFsOpen #3:failed handle alloced\0\0\0\0\0\0\0"
    "cvFsOpen #2:illegal device name";

char cvFsOpen_4_device_not_found[32] = "cvFsOpen #4:device not found";

char cvFsOpen_5_vtbl_error[24] = "cvFsOpen #5:vtbl error";

char cvFsOpen_6_open_failed[24] = "cvFsOpen #6:open failed";

/* Opens a file on the device in its path, or on the default device; 0 on an error. */
// src: DW4 src/cri/cvfs.c cvFsOpen
CvFsHandle *cvFsOpen(const char *path, void *atr, int rw) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsHandle *hdl;
    CvFsVtbl *vtbl;

    if (path == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsOpen_1_illegal_file_name);
        return 0;
    }
    hdl = allocCvFsHn();
    if (hdl == 0) {
        cvFsError(cvFsOpen_3_failed_handle_alloced);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    hdl->vtbl = vtbl;
    if (vtbl == 0) {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_4_device_not_found);
        return 0;
    }
    if (vtbl->open != 0) {
        hdl->fd = vtbl->open(fname, atr, rw);
    } else {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_5_vtbl_error);
        return 0;
    }
    if (hdl->fd == 0) {
        releaseCvFsHn(hdl);
        cvFsError(cvFsOpen_6_open_failed);
        return 0;
    }
    return hdl;
}

