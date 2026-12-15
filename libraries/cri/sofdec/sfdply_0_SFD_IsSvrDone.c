// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_IsSvrDone.c */
/* CRI Sofdec handles: whether the server has nothing to do.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern SfdPly *sfply_handles[8];

/* Whether the server has nothing to do for any handle. */
// src: DW4 src/cri/sfdply.c SFD_IsSvrDone
int SFD_IsSvrDone(void) {
    SfdPly **slot = sfply_handles;
    int i;
    for (i = 0; i < 8; i++) {
        SfdPly *h = *slot++;
        if (h != 0 && SFD_IsHnSvrWait(h) == 0) {
            return 0;
        }
    }
    return 1;
}
