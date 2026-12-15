// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_Exec.c */
/* CRI Sofdec server: running it once.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */

int mwsfsvr_ExecServer(void *obj);

/* Runs the server once. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_Exec
void mwsfsvr_Exec(void) {
    mwsfsvr_ExecServer(0);
}
