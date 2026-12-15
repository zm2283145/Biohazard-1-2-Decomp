// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_SetSvrHooks.c */
/* CRI Sofdec server: the functions called before and after its players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Registers the functions the server calls before and after its players. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_SetSvrHooks
void mwsfsvr_SetSvrHooks(void (*preFn)(void *obj), void *preObj, void (*postFn)(void *obj), void *postObj) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->preSvrFn = preFn;
    work->preSvrObj = preObj;
    work->postSvrFn = postFn;
    work->postSvrObj = postObj;
}
