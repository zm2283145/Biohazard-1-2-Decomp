// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdlib_2_f2.c */
/* CRI Sofdec library: ending its parts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdlib.c. */
#define SFHDS_Finish func_00168C08
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Ends the header part. */
// src: DW4 src/cri/sfdlib.c sfd_FinishModules
void sfd_FinishModules(void) {
    SFHDS_Finish();
}
