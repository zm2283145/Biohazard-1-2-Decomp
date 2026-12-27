// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > m2verr.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2verr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "cri/m2v.h"

void M2VERR_InitErrInf(M2vErrInf *inf);
int m2verr_SetCodeSub(M2vErrInf *inf, int code);

M2vErrInf m2verrinf = {
    0,
    0,
    0,
    { 0, 0 },
};

// src: DW4 src/cri/m2verr.c M2VERR_Init
void M2VERR_Init(void) {
    M2VERR_InitErrInf(&m2verrinf);
}


// src: DW4 src/cri/m2verr.c M2VERR_InitErrInf
void M2VERR_InitErrInf(M2vErrInf *inf) {
    inf->func = 0;
    inf->obj = 0;
    inf->code = 0;
    inf->reserved[0] = 0;
    inf->reserved[1] = 0;
}


// src: DW4 src/cri/m2verr.c M2V_SetErrFunc
void M2V_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj) __asm__("m2v_SetErrFunc");
void M2V_SetErrFunc(M2vObj *hn, int (*func)(void *obj), void *obj) {
    M2vErrInf *inf;

    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030203);
        return;
    }
    inf = &hn->err;
    inf->func = func;
    inf->obj = obj;
}


// src: DW4 src/cri/m2verr.c M2V_GetErrInf
void M2V_GetErrInf(M2vObj *hn, M2vErrInf *inf) __asm__("m2v_GetErrInf");
void M2V_GetErrInf(M2vObj *hn, M2vErrInf *inf) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030204);
        return;
    }
    *inf = hn->err;
}


// src: DW4 src/cri/m2verr.c M2VERR_SetCode
int M2VERR_SetCode(M2vObj *hn, int code) {
    if (hn == 0) {
        m2verr_SetCodeSub(&m2verrinf, code);
    } else {
        m2verr_SetCodeSub(&hn->err, code);
    }
    return code;
}


// src: DW4 src/cri/m2verr.c m2verr_SetCodeSub
int m2verr_SetCodeSub(M2vErrInf *inf, int code) {
    inf->code = code;
    if (code != 0) {
        code = (int)inf->func;
        if (code != 0) {
            code = inf->func(inf->obj);
        }
    }
    return code;
}
