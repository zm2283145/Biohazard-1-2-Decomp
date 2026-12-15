// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > vuGetDMAUseState_f2.c */
/* main: Sony and C runtime library code (medius). */
#define D_004E1D54 sfxcnv_forcesplit
#define vuGetDMAUseState func_0017CEF8

extern int D_004E1D54;

/* SFX_GetForceSplit in Outbreak, of the movie library: returns the colour converter's force split flag. */
// src: SYPHON src/lib/medius/medius_107.c vuGetDMAUseState
int vuGetDMAUseState(void) { return D_004E1D54; }
