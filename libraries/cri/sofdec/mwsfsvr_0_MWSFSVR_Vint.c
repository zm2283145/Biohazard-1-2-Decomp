// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_Vint.c */
/* CRI Sofdec server: the vertical interrupt function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */

void mwsfsvr_VsyncProc(void);

/* The function registered for the vertical interrupt. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_Vint
int MWSFSVR_Vint(void) {
    mwsfsvr_VsyncProc();
    return 0;
}
