// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_ChkCondDfl.c */
/* CRI Sofdec handles: checking the default conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern int SFPLY_cond_dfl_guard[];

/* Reports an error when the mark after the table of default conditions is not where it should be. */
// src: DW4 src/cri/sfdply.c sfply_ChkCondDfl
void sfply_ChkCondDfl(void) {
    if (SFPLY_cond_dfl_guard[0] != 0x5A5A5A5A) {
        sfd_ReportError(0, 0xFF000201);
    }
}
