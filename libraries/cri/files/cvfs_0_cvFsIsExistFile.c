// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsIsExistFile.c */
/* CRI file system (CVFS): asking for a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsIsExistFile_1_illegal_file_name[40] = "cvFsIsExistFile #1:illegal file name";

char cvFsIsExistFile_3_device_not_found[40] = "cvFsIsExistFile #3:device not found";

char cvFsIsExistFile_4_vtbl_error[32] = "cvFsIsExistFile #4:vtbl error";

/* Whether the file exists, asked from the device in its path; 0 on an error. */
// src: DW4 src/cri/cvfs.c cvFsIsExistFile
int cvFsIsExistFile(const char *path) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;

    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsIsExistFile_1_illegal_file_name);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* @bug: a missing device is reported, but its table is read all the same. */
        cvFsError(cvFsIsExistFile_3_device_not_found);
    }
    if (vtbl->is_exist_file != 0) {
        return vtbl->is_exist_file(fname);
    }
    cvFsError(cvFsIsExistFile_4_vtbl_error);
    return 0;
}
