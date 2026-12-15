// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > func_00BD9840_1.c */
/* CRI MPV decoder: the M2V handle under each MPV handle. */
#ifdef VERSION_F2   /* File 2's name for this one */
#define mpvhook_Create func_0014FF80
#endif
#include "cri/mpv_ob.h" /* Outbreak's layout */

M2vObj *mpvhook_Create(void);
void mpvhook_Destroy(M2vObj *hn);

/* Makes the M2V handle for an MPV handle. NULL when there is none to be had. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
M2vObj *MPVM2V_Create(MpvHn *hn) {
    return mpvhook_Create();
}

/* Frees the M2V handle of an MPV handle. */
void MPVM2V_Destroy(MpvHn *hn) {
    mpvhook_Destroy(hn->lower);
}
