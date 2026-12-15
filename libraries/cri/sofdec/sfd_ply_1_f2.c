// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_ply_1_f2.c */
/* CRI ADX on the PS2: running the vertical sync group.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c. */

void SVM_ExecSvrVsync(void);

/* Runs the server functions of the vertical sync group. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C
void func_0012B218(void) {
    SVM_ExecSvrVsync();
}
