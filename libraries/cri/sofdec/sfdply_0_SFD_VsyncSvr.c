// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_VsyncSvr.c */
/* CRI Sofdec handles: starting the part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */

void sfply_ChkCondDfl(void);

/* Checks the default conditions; the same code as DW4's SFD_VsyncSvr with another call. */
// src: DW4 src/cri/sfdply.c SFD_VsyncSvr
void SFPLY_Init(void) {
    sfply_ChkCondDfl();
}
