// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00325360.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00325360.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_003EE338 sfx_libwork
#define sfd_ReleaseHn SFXZ_Destroy
#define sfxalp_ReleaseHn SFXA_Destroy
#include "cri/MpvHandle.h"
#include "cri/eeKernel_3.h"

extern void sfxalp_ReleaseHn(int a0);

extern int D_003EE338;

// src: GODHAND src/cod/00325360.c SFX_Destroy
void SFX_Destroy(int a0)  {
    int s0;
    int arg;
    if (!a0) return;
    arg = *(int *)(a0 + 0x24);
    s0 = *(int *)(a0 + 0x30);
    *(int *)a0 = 0;
    sfd_ReleaseHn(arg);
    sfxalp_ReleaseHn(s0);
    D_003EE338 = D_003EE338 - 1;
}
