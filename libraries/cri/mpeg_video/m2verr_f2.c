// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > m2verr_f2.c */
/* CRI M2V movie decoder: its error function and error record. */
#include "cri/m2v.h"

/* Sets the function a decoder calls on an error; an invalid handle is an error itself. */
// src: DW4 src/cri/m2verr.c M2V_SetErrFunc
void m2v_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj) {
    M2vErrInf *inf;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030203);
        return;
    }
    inf = &hn->err;
    inf->func = func;
    inf->obj = obj;
}

/* Copies a decoder's error record out; an invalid handle is an error itself. */
// src: DW4 src/cri/m2verr.c M2V_GetErrInf
void m2v_GetErrInf(M2vObj *hn, M2vErrInf *inf) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030204);
        return;
    }
    *inf = hn->err;
}
