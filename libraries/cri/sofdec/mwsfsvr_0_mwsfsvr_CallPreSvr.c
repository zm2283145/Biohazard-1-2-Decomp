// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_CallPreSvr.c */
/* CRI Sofdec server: the function called before its players.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Calls the function registered to run before the server's players. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_CallPreSvr
void mwsfsvr_CallPreSvr(void) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    void (*fn)(void *obj) = work->preSvrFn;
    void *obj = work->preSvrObj;

    if (fn != 0) {
        fn(obj);
    }
}
