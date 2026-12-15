// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > m2vlib_2_f2.c */
/* CRI M2V movie decoder: freeing a handle and setting conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c. */
#define mpvhook_MbCbFn invoke_installed_M2V_default_noop_hook_or_zero_candidate
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/mpv.h"

extern M2vLibWork m2vlib_libwork;

void m2vlib_SetCondAll(int no, M2vCondFn fn);

/* Frees a decoder handle (state 1); an invalid one is an error. */
// src: DW4 src/cri/m2vlib.c M2V_Destroy
void M2V_Destroy(M2vObj *hn) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    hn->stat = 1;
}

/* Sets condition no of a decoder or, without a handle, of every decoder and of the library. Condition 8 is a
   function and gets the empty one when fn is 0. */
// src: DW4 src/cri/m2vlib.c M2V_SetCond
void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn) {
    M2vCondFn *cond;

    if (no == 8 && fn == 0) {
        fn = mpvhook_MbCbFn;
    }
    if (hn == 0) {
        m2vlib_SetCondAll(no, fn);
        cond = m2vlib_libwork.cond;
    } else {
        if (M2VLIB_CheckHn(hn) != 0) {
            M2VERR_SetCode(0, 0xFF030202);
            return;
        }
        cond = hn->cond;
    }
    cond[no] = fn;
}
