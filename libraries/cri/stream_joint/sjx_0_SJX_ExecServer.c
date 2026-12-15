// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_ExecServer.c */
/* CRI joint exchange between the EE and the IOP (SJX): its server.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
#include "cri/dtx.h"

/* Moves the waiting data of all links. */
// src: DW4 src/cri/sjx.c SJX_ExecServer
void SJX_ExecServer(void) {
    DTX_ExecServer();
}
