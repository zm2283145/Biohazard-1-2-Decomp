// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdlib_scan2.c */
/* CRI Sofdec library: the size of a handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */

#define SFD_HN_SIZE 11136 /* sizeof(SfdPly) in Outbreak */

/* Whether size is the size of a Sofdec handle. */
// src: DW4 src/cri/sfdlib.c SFD_IsHnSize
int SFD_IsHnSize(void *work, int size) {
    return size == SFD_HN_SIZE;
}
