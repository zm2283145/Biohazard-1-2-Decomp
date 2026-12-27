// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_ChkCondDfl.c */
/* CRI Sofdec handles: checking the default conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* 73 conditions, then the mark the function below checks */
int SFPLY_cond_dfl[104] = {
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
    1, 1, 0, 1, 0, 1, -3, 1, -4, 1, 0, 3,
    4096, 0, 1, 60, 1, -1, -1, 0, 0, 0, 0, 0,
    0, 0, 1, 1, -30000, -14000, 8000, 59940, 4000, 4000, 41, 0,
    0, 0, 0, 5, 0, 5, 35820000, 0, 0, 0, 2147483647, 0,
    0, 1, 10, 16683, 200000, 0, 0, 1, 66732, 133464, 512000, 1,
    1, 0x5A5A5A5A,
};
extern int SFPLY_cond_dfl_guard[];      /* = &SFPLY_cond_dfl[73] */

/* Reports an error when the mark after the table of default conditions is not where it should be. */
// src: DW4 src/cri/sfdply.c sfply_ChkCondDfl
void sfply_ChkCondDfl(void) {
    if (SFPLY_cond_dfl_guard[0] != 0x5A5A5A5A) {
        sfd_ReportError(0, 0xFF000201);
    }
}
