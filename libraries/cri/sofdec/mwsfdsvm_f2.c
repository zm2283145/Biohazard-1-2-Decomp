// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdsvm_f2.c */
/* CRI Sofdec server: taking the sync lock.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsvm.c. */

void SVM_LockSync(void);

/* Takes the sync lock and returns 1. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34C84
int MWSFSVM_LockSync(void) {
    SVM_LockSync();
    return 1;
}
