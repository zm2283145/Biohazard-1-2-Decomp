// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_CallPostSvr.c */
/* CRI Sofdec server: the function called after its players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Calls the function registered to run after the server's players. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_CallPostSvr
void mwsfsvr_CallPostSvr(void) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    void *obj = work->postSvrObj;
    void (*fn)(void *obj) = work->postSvrFn;

    if (fn != 0) {
        fn(obj);
    }
}
