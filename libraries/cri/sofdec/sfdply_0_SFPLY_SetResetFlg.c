// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPLY_SetResetFlg.c */
/* CRI Sofdec handles: marking a reset.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c. */

extern int sfply_reset_flg;

/* Marks whether a handle is being reset. */
// src: DW4 src/cri/sfdply.c SFPLY_SetResetFlg
void SFPLY_SetResetFlg(int on) {
    sfply_reset_flg = on;
}
