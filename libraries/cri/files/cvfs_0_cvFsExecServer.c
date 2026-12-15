// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > files > cvfs_0_cvFsExecServer.c */
/* CRI file system (CVFS): the server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cvfs.c. */
#include "cri/cri_cvfs.h"

/* Runs the server function of every device that has one. */
// src: DW4 src/cri/cvfs.c cvFsExecServer
void cvFsExecServer(void) {
    int i;

    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].vtbl != 0 && cvfs_devices[i].vtbl->exec_server != 0) {
            cvfs_devices[i].vtbl->exec_server();
        }
    }
}
