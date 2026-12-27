// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsLoadDirInfo.c */
/* CRI file system (CVFS): reading a directory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

char cvFsIsExistFile_2_illegal_device_name[40] = "cvFsIsExistFile #2:illegal device name";

/* Has the path's device read up to nfile directory entries into work; returns how many it read. */
// src: DW4 src/cri/cvfs.c cvFsLoadDirInfo
int cvFsLoadDirInfo(const char *path, void *work, int nfile) {
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int nload;

    getDevName(devname, fname, path);
    nload = 0;
    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            cvFsError(cvFsIsExistFile_2_illegal_device_name);
            return 0;
        }
    }
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl != 0 && vtbl->load_dir_info != 0) {
        nload = vtbl->load_dir_info(path, work, nfile);
    }
    return nload;
}

