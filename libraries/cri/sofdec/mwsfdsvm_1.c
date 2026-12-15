// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdsvm_1.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsvm.c. */
#define fn_800599E4 SVM_LockRsc
#include "cri/mwply_2.h"

extern void fn_800599E4(void);

// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CC8
int MWSFSVM_LockRsc(void) {
    fn_800599E4();
    return 1;
}
