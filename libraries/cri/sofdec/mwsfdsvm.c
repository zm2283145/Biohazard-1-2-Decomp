// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdsvm.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsvm.c. */
#define fn_800597F4 SVM_UnlockVar
#define fn_800599E4 SVM_LockVar
#include "cri/mwply_2.h"

extern void fn_800597F4(void);
extern void fn_800599E4(void);

// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CC8
int MWSFSVM_LockVar(void) {
    fn_800599E4();
    return 1;
}

// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34CA8
void MWSFSVM_UnlockVar(int state) {
    fn_800597F4();
}

void SVM_LockSync(void);

int MWSFSVM_LockSync(void) {
    SVM_LockSync();
    return 1;
}
