// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsst_scan2.c */
/* CRI Sofdec player: the smaller work sizes of the input stream of its own (SST).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsst.c. */

/* The smaller sizes: the stream's work, its ring buffer and the ring's extra part; returns their sum. */
// src: DW4 src/cri/mwsfsst.c mwsst_GetWorkSizes
int mwsst_GetWorkSizes(int *size0, int *size1, int *size2) {
    *size0 = 0x249E4;
    *size1 = 0x6D60;
    *size2 = 0x800;
    return *size0 + *size1 + *size2;
}
