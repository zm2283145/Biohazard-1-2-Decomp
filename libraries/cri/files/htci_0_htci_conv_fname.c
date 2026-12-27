// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > htci_0_htci_conv_fname.c */
/* CRI host file system (HTCI): turning a file name into the path to open.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/htci.c. */
#include "cri/string_2.h"

char htci_root_dir[264] = {0};
char htci_prefix[40] = {0};
int htci_is_inc_colon(const char *path);

char D_0021EDC8[8] = "host";

/* 1 when the name starts with "host", the disk of the development PC. */
// src: DECOMPME NDaCW.c htci_is_bgn_host
int htci_is_bgn_host(const char *str) {
    char copy[6];

    memset(copy, 0, 6);
    memcpy(copy, str, 4);
    copy[5] = '\0';
    return strcmp(copy, D_0021EDC8 /* "host" */) == 0;
}

/* Builds the path to open from a file name: the device prefix unless the name carries one, the root directory on
   the host disk, and slashes for backslashes. */
// src: DW4 src/cri/htci.c htci_conv_fname
void htci_conv_fname(const char *name, char *out) {
    char c;
    int len;
    int i;
    out[0] = 0;
    if (htci_is_inc_colon(name) == 0) {
        strcpy(out, htci_prefix);
    }
    if (htci_is_bgn_host(out) == 1) {
        strcat(out, htci_root_dir);
        c = htci_root_dir[strlen(htci_root_dir) - 1];
        if (c != '\\' && c != '/' && c != 0 && name[0] != '\\' && name[0] != '/') {
            strcat(out, "/");
        }
    }
    strcat(out, name);
    len = strlen(out);
    for (i = 0; i < len; i++) {
        if (out[i] == '\\') {
            out[i] = '/';
        }
    }
}
