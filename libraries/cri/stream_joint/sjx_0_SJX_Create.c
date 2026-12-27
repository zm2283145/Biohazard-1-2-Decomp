// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Create.c */
/* CRI joint exchange between the EE and the IOP (SJX): making a link.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
#define SJX_MAX_OBJ 32
#include "cri/sj.h"
#include "cri/string_2.h"
#include "cri/dtx.h"
#include "sdk/libkernl.h"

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

SjxObj sjx_obj[SJX_MAX_OBJ] = {0};

char D_0021F7D0[40] = {
    "\105\060\061\060\060\064\060\061\072\040\143\141\156\047\164\040\143\162\145\141"
    "\164\145\040\123\112\130\040\157\146\040\111\117\120\012"
};

/* Links a line of a joint on the EE with a joint on the IOP, so that its data goes over; 0 when all 32 links are
   taken or the IOP refuses. */
// src: DW4 src/cri/sjx.c SJX_Create
SjxObj *SJX_Create(SfdSj *sj, void *sjrmt, int line) {
    int request[4];
    SjxObj *sjx;
    int i;

    for (i = 0; i < SJX_MAX_OBJ; i++) {
        sjx = &sjx_obj[i];
        if (sjx->used == 0) {
            break;
        }
    }
    if (i == SJX_MAX_OBJ) {
        return 0;
    }
    memset(sjx, 0, sizeof(*sjx));
    sjx->sj = sj;
    sjx->line = line;
    sjx->sjrmt = sjrmt;
    request[0] = (int)sj;
    request[1] = (int)sjrmt;
    request[2] = line;
    request[3] = (int)sjx;
    sjx->iopsjx = DTX_CallUrpc(SJX_RPC_CREATE, request, 4, request, 1);
    if (sjx->iopsjx == 0) {
        scePrintf(D_0021F7D0 /* "E0100401: can't create SJX of IOP\n" */);
        return 0;
    }
    sjx->used = 1;
    return sjx;
}
