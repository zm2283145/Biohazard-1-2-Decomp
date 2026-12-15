// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwPlyIsSvrBdr.c */
/* CRI Sofdec server: whether it is not running.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */

int MWSFSVR_GetMwsfdSvrFlg(void);

/* Whether the server is not running. */
// src: DW4 src/cri/mwsfsvr.c mwPlyIsSvrBdr
int mwPlyIsSvrBdr(void) {
    return MWSFSVR_GetMwsfdSvrFlg() != 1;
}
