// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_ply_f2.c */
/* CRI ADX on the PS2: running the user's vertical sync group, and the lock level.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c. */

extern int adxm_lock_level;

void SVM_ExecSvrUsrVsync(void);

/* Runs the server functions the game has set for the vertical sync. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C
void func_0012B200(void) {
    SVM_ExecSvrUsrVsync();
}

/* How deep the ADX threads are locked. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2B348
int func_0012BA68(void) {
    return adxm_lock_level;
}
