// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_SearchFreeHn.c */
/* CRI Sofdec handles: finding a free place.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern SfdPly *sfply_handles[8];

/* The first free place for a handle; -1 when there is none. */
// src: DW4 src/cri/sfdply.c sfply_SearchFreeHn
int sfply_SearchFreeHn(void) {
    SfdPly **slot = sfply_handles;
    int i;
    for (i = 0; i < 8; i++) {
        if (*slot++ == 0) {
            return i;
        }
    }
    return -1;
}
