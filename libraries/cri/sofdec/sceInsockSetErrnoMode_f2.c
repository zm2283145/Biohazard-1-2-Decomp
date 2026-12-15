// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sceInsockSetErrnoMode_f2.c */
/* main: Sony and C runtime library code (libinsck). */
#define D_00492CE0 sfxcnv_forcesplit
#define sceInsockSetErrnoMode func_0017CEE8

extern int D_00492CE0;

/* SFX_SetForceSplit in Outbreak, of the movie library: sets the colour converter's force split flag. */
// src: SYPHON src/lib/libinsck/libinsck_2.c sceInsockSetErrnoMode
void sceInsockSetErrnoMode(int arg0) {
    D_00492CE0 = arg0;
}
