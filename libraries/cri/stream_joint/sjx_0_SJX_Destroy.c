// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Destroy.c */
/* CRI joint exchange between the EE and the IOP (SJX): ending a link.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
#include "cri/sj.h"
#include "cri/dtx.h"

enum SjxRpc {
    SJX_RPC_CREATE = 0,
    SJX_RPC_DESTROY = 1,
    SJX_RPC_START = 3
};

struct SjxObj {
    signed char used;
    unsigned short cnt;
    SfdSj *sj;
    void *sjrmt;
    int line;
    int iopsjx;
};

/* Ends a link on both sides. */
// src: DW4 src/cri/sjx.c SJX_Destroy
void SJX_Destroy(SjxObj *sjx) {
    int request[1];

    request[0] = sjx->iopsjx;
    DTX_CallUrpc(SJX_RPC_DESTROY, request, 1, 0, 0);
    sjx->used = 0;
}
