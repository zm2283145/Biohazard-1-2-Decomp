// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_toUpperStr.c */
/* CRI file system (CVFS): splitting a path into device and file name.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

/* Puts the letters a to z of a text in capitals. */
// src: DW4 src/cri/cvfs.c toUpperStr
void toUpperStr(char *str) {
    unsigned int len;
    unsigned int i;
    int c;

    len = strlen(str);
    for (i = 0; i < len + 1; i++) {
        c = ((unsigned char *)str)[i];
        if (c >= 'a' && c <= 'z') {
            str[i] = c - ('a' - 'A');
        }
    }
}

/* Splits "device:file" into both parts, the device in capitals. A path without a colon, or with a single letter
   before it, is all file name and leaves devname empty. */
// src: DW4 src/cri/cvfs.c getDevName
void getDevName(char *devname, char *fname, const char *path) {
    int i;
    int j;

    if (path == 0) {
        return;
    }
    for (i = 0; i < CVFS_PATH_SIZE - 7 && path[i] != ':' && path[i] != 0; i++) {
        devname[i] = path[i];
    }
    if (path[i] == 0) {
        devname[i] = 0;
        memcpy(fname, devname, strlen(devname) + 1);
        devname[0] = 0;
        return;
    }
    devname[i] = 0;
    i++;
    if (i == 2) {
        devname[0] = 0;
        i = 0;
    }
    for (j = i; j < CVFS_PATH_SIZE - 7 && path[j] != 0; j++) {
        fname[j - i] = path[j];
    }
    fname[j - i] = 0;
    toUpperStr(devname);
}
