// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPLY_GetResetFlg.c */
/* CRI Sofdec handles: whether one is being reset.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */

extern int sfply_reset_flg;

/* Whether a handle is being reset. */
// src: DW4 src/cri/sfdply.c SFPLY_GetResetFlg
int SFPLY_GetResetFlg(void) {
    return sfply_reset_flg;
}
