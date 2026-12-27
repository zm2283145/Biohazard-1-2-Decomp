// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > stream joint > sjcrs.c */
/* CRI stream joints (SJ): the lock around them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjcrs.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define sjcrs_svr_cnt rna_crs_lvl
#endif
#include "cri/svm.h"
#include "cri/sj.h"

extern int sjcrs_svr_cnt;
int *SJCRS_ClearWord(void) __asm__("SJCRS_Init");

int sjcrs_word __attribute__((aligned(8))) = 0;

#ifdef VERSION_F2
int rna_crs_lvl = 0;
#else
int sjcrs_svr_cnt = 0;
#endif

/* Closes the lock: clears the count of servers at work. */
// src: DW4 src/cri/sjcrs.c SJCRS_Finish
void SJCRS_Finish(void) {
    sjcrs_svr_cnt = 0;
}

/* Counts one more server at work. */
// src: DW4 src/cri/sjcrs.c SJCRS_BeginSvr
void SJCRS_BeginSvr(void) {
    sjcrs_svr_cnt++;
}

/* Counts one server less at work. */
// src: DW4 src/cri/sjcrs.c SJCRS_EndSvr
void SJCRS_EndSvr(void) {
    sjcrs_svr_cnt--;
}

/* Sets up the lock: clears one word. The symbol lists call it SJCRS_Init. */
// src: DW4 src/cri/sjcrs.c SJCRS_ClearWord

int *SJCRS_ClearWord(void) {
    sjcrs_word = 0;
    return &sjcrs_word; /* match: the game leaves the address in the result register; no caller reads it. */
}

/* Keeps other threads out of the stream joints. */
// src: DW4 src/cri/sjcrs.c SJCRS_Lock
void SJCRS_Lock(void) {
    SVM_Lock();
}

/* Lets other threads at the stream joints again. */
// src: DW4 src/cri/sjcrs.c SJCRS_Unlock
void SJCRS_Unlock(void) {
    SVM_Unlock();
}
