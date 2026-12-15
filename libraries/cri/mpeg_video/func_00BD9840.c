// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > func_00BD9840.c */
/* CRI MPV decoder: closing the M2V decoder under it. */
void mpvhook_Finish(void);

/* Closes the M2V decoder. */
// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
void MPVM2V_Finish(void) {
    mpvhook_Finish();
}
