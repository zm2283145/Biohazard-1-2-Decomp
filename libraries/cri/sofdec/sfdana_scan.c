// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdana_scan.c */
/* CRI Sofdec stream analysis: the mux rate of a pack header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c. */
#include "cri/mps_ob.h" /* Outbreak's layout */

/* Reads the mux rate from a pack header. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyMuxRate
void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate) {
    MpsPackHd hd;
    int consumed;
    int flags;
    MpsHn *mps;

    mps = MPS_Create();
    if (mps != 0) {
        /* @bug: the parser is freed only when a pack header was read. */
        MPS_DecodeChunk(mps, pack, size, &consumed, &flags);
        if (flags & MPS_SC_PACK) {
            MPS_GetPackHd(mps, &hd);
            MPS_Destroy(mps);
            *muxRate = hd.muxRate;
        }
    }
}
