// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Reset.c */
/* CRI joint exchange between the EE and the IOP (SJX): starting a link anew.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
#include "cri/sj.h"

struct SjxObj {
    signed char used;
    unsigned short cnt;
    SfdSj *sj;
    void *sjrmt;
    int line;
    int iopsjx;
};

/* Starts a link anew: chunks sent from now on carry the next number. */
// src: DW4 src/cri/sjx.c SJX_Reset
void SJX_Reset(SjxObj *sjx) {
    sjx->cnt = sjx->cnt + 1;
}
