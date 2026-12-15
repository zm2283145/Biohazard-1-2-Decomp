// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_scan2.c */
/* CRI stream splitter (MPS): setting up its work area.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c. */
#include "cri/mps_ob.h" /* Outbreak's layout */

extern MpsWork *mps_work;
void mpslib_InitErr(MpsErr *err);

/* Clears the work area, which holds the error record and nhn handles, and marks every handle as free. */
// src: DW4 src/cri/mps.c mpslib_InitLibWork
int mpslib_InitLibWork(int nhn, MpsWork *work) {
    MpsHn *hn;
    int i;

    mps_work = work;
    UTY_MemsetDword(work, 0, nhn * 48 + 4); /* 192 bytes a handle */
    mpslib_InitErr(&mps_work->err);
    mps_work->nhn = nhn;
    hn = mps_work->hn;
    for (i = 0; i < nhn; i++) {
        hn->stat = MPS_HN_FREE;
        hn++;
    }
    return 0;
}
