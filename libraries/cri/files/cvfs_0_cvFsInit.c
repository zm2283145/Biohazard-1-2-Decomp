// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsInit.c */
/* CRI file system (CVFS): starting the library.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"

char D_0021D3F8[56] = "\nCVFS/PS2EE Ver.2.34 Build:Jul 28 2003 17:50:08\n";

int cvfs_init_cnt = 0;

/* Clears the handles, devices and default device when the first user starts the library. */
// src: DW4 src/cri/cvfs.c cvFsInit
void cvFsInit(void) {
    extern char *volatile cvfs_build;
    int i;

    (void)cvfs_build; /* keeps the build text in the program */
    if (cvfs_init_cnt == 0) {
        for (i = 0; i < CVFS_MAX_HANDLES; i++) {
            cvfs_handles[i].vtbl = 0;
            cvfs_handles[i].fd = 0;
        }
        for (i = CVFS_MAX_DEVICES - 1; i >= 0; i--) {
            cvfs_devices[i].name[0] = 0;
        }
        memset(cvfs_defdev, 0, sizeof(cvfs_defdev));
        cvfs_defdev[0] = 0;
    }
    cvfs_init_cnt++;
}

extern char D_0021D3F8[];

unsigned int cvfs_build[1] = {
    (unsigned int)D_0021D3F8,
};
