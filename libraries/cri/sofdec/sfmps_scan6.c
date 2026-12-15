// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan6.c */
/* CRI Sofdec stream splitter: its set-up for a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */

void sfmps_InitInf(SfdMpsPrm *prm);
void sfmps_ErrFn(void *hn, int code);
int sfmps_DestroySub(MpsHn *mps);

/* Gives the splitter of a handle its work and a demultiplexer. */
// src: DW4 src/cri/sfmps.c SFMPS_Create
int SFMPS_Create(SfdPly *hn) {
    SfdMpsPrm *prm = &hn->mps;
    MpsHn *mps;
    int r;

    hn->trn[1].hn.mps = prm;
    sfmps_InitInf(prm);
    mps = MPS_Create();
    if (mps == 0) {
        return sfd_ReportError(hn, 0xFF000D08);
    }
    r = MPS_SetErrFn(mps, (MpsErrFn)sfmps_ErrFn, hn);
    if (r != 0) {
        sfmps_DestroySub(mps);
        return sfd_ReportError(hn, 0xFF000D09);
    }
    prm->mps = mps;
    return r;
}
