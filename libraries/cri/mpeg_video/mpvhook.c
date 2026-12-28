// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > mpeg video > mpvhook.c */
/* CRI MPV's hooks: each wrapper calls the M2V (MPEG-2) decoder entry point that mpv_InstallHooks put in the table,
   when there is one. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/mpvhook.c. The table's pointers are named after the m2vapi_ entry each one holds; the #defines map the
   donor's pointer names to them. */

#ifdef VERSION_F2   /* File 2 keeps its earlier name for this one: m2vlib calls it by it */
#define mpvhook_MbCbFn invoke_installed_M2V_default_noop_hook_or_zero_candidate
#endif
#define mpvhook_fn_Init m2vapi_Init
#define mpvhook_fn_Finish m2vapi_Finish
#define mpvhook_fn_Create m2vapi_Create
#define mpvhook_fn_Destroy m2vapi_Destroy
#define mpvhook_fn_SetCond m2vapi_SetCond
#define mpvhook_fn_MbCbFn m2vapi_MbCbFn
#define mpvhook_fn_SetErrFunc m2vapi_SetErrFunc
#define mpvhook_fn_GetErrInf m2vapi_GetErrInf
#define mpvhook_fn_DecodeFrm m2vapi_DecodeFrm
#define mpvhook_fn_SkipFrm m2vapi_SkipFrm
#include "cri/mpv.h"
#include "cri/mpvhook.h"

/* Says whether a decoder has been hooked in. */
// src: DW4 src/cri/mpvhook.c mpvhook_IsInstalled
int mpvhook_IsInstalled(void) {
    return mpvhook_installed;
}

/* Returns the decoder's version text, or 0 with no decoder. */
// src: DW4 src/cri/mpvhook.c mpvhook_GetVersionStr
char *mpvhook_GetVersionStr(void) {
    if (mpvhook_fn_GetVersionStr != 0) {
        return mpvhook_fn_GetVersionStr();
    }
    return 0;
}

/* Starts the decoder with room for nobj handles. */
// src: DW4 src/cri/mpvhook.c mpvhook_Init
void mpvhook_Init(int nobj, char *work, unsigned int size) {
    if (mpvhook_fn_Init != 0) {
        mpvhook_fn_Init(nobj, work, size);
    }
}

/* Shuts the decoder down. */
// src: DW4 src/cri/mpvhook.c mpvhook_Finish
void mpvhook_Finish(void) {
    if (mpvhook_fn_Finish != 0) {
        mpvhook_fn_Finish();
    }
}

/* Makes a decoder handle, or returns 0 with no decoder. */
// src: DW4 src/cri/mpvhook.c mpvhook_Create
M2vObj *mpvhook_Create(void) {
    if (mpvhook_fn_Create != 0) {
        return mpvhook_fn_Create();
    }
    return 0;
}

/* Frees a decoder handle. */
// src: DW4 src/cri/mpvhook.c mpvhook_Destroy
void mpvhook_Destroy(M2vObj *lower) {
    if (mpvhook_fn_Destroy != 0) {
        mpvhook_fn_Destroy(lower);
    }
}

/* The macroblock callback. */
// src: DW4 src/cri/mpvhook.c mpvhook_MbCbFn
void mpvhook_MbCbFn(void) {
    if (mpvhook_fn_MbCbFn != 0) {
        mpvhook_fn_MbCbFn();
    }
}

/* Sets one decoding condition of a handle. */
// src: DW4 src/cri/mpvhook.c mpvhook_SetCond
void mpvhook_SetCond(M2vObj *lower, int no, M2vCondFn fn) {
    if (mpvhook_fn_SetCond != 0) {
        mpvhook_fn_SetCond(lower, no, fn);
    }
}

/* Sets the function a handle reports its errors to. */
// src: DW4 src/cri/mpvhook.c mpvhook_SetErrFunc
void mpvhook_SetErrFunc(M2vObj *lower, int (*func)(void *obj), void *obj) {
    if (mpvhook_fn_SetErrFunc != 0) {
        mpvhook_fn_SetErrFunc(lower, func, obj);
    }
}

/* Copies out a handle's error record. */
// src: DW4 src/cri/mpvhook.c mpvhook_GetErrInf
void mpvhook_GetErrInf(M2vObj *lower, M2vErrInf *inf) {
    if (mpvhook_fn_GetErrInf != 0) {
        mpvhook_fn_GetErrInf(lower, inf);
    }
}

/* Decodes a frame. */
// src: DW4 src/cri/mpvhook.c mpvhook_DecodeFrm
void mpvhook_DecodeFrm(void) {
    if (mpvhook_fn_DecodeFrm != 0) {
        mpvhook_fn_DecodeFrm();
    }
}

/* Skips a frame of the stream sj. */
// src: DW4 src/cri/mpvhook.c mpvhook_SkipFrm
void mpvhook_SkipFrm(M2vObj *lower, SfdSj *sj) {
    if (mpvhook_fn_SkipFrm != 0) {
        mpvhook_fn_SkipFrm(lower, sj);
    }
}

int mpvhook_installed __attribute__((section(".data.mpvhook_installed"))) = 0;

unsigned int __mpvhook_ver __asm__("mpvhook_fn_GetVersionStr") __attribute__((section(".data.mpvhook_installed"))) = 0;
unsigned int __m2v_Init[2] __asm__("m2vapi_Init") = { 0, 0 };
unsigned int __m2v_Create[2] __asm__("m2vapi_Create") = { 0, 0 };
unsigned int __m2v_SetCond[2] __asm__("m2vapi_SetCond") = { 0, 0 };
unsigned int __m2v_SetErrFunc[2] __asm__("m2vapi_SetErrFunc") = { 0, 0 };
unsigned int __m2v_DecodeFrm[2] __asm__("m2vapi_DecodeFrm") = { 0, 0 };
unsigned int __m2v_SetUsrSj[2] __asm__("m2vapi_SetUsrSj") = { 0, 0 };
unsigned int __m2v_GetPicUsr[2] __asm__("m2vapi_GetPicUsr") = { 0, 0 };
unsigned int __m2v_GetPicAtr[2] __asm__("m2vapi_GetPicAtr") = { 0, 0 };
unsigned int __m2v_GetVbvBufSiz[2] __asm__("m2vapi_GetVbvBufSiz") = { 0, 0 };
