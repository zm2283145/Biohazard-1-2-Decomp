// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVM_Init.c */
/* CRI Sofdec server: starting the server manager.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/svm.h"

extern int mwsfsvr_vint_svr_id;
extern int mwsfsvr_vsync_svr_id;
extern int mwsfsvr_mwidle_svr_id;
extern int mwsfsvr_main_svr_id;

/* Starts the server manager with no function registered by the player. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Init
void MWSFSVM_Init(void) {
    SVM_Init();
    mwsfsvr_vint_svr_id = 0;
    mwsfsvr_vsync_svr_id = 0;
    mwsfsvr_mwidle_svr_id = 0;
    mwsfsvr_main_svr_id = 0;
}
