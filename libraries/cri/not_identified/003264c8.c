// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 003264c8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003264c8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define func_0031DE10 __muldi3
#define func_003B7FE0 __divdi3
#include "cri/globals_2.h"

extern long long func_0031DE10(long long, long long);

extern long long func_003B7FE0(long long, long long);

// src: GODHAND src/cod/003264c8.c SFTST_GoNextFrame
void SFTST_GoNextFrame(char *a0, char *a1)  {
    long long r, r2;
    if (*(int *)(a0 + 0xC) == 0) {
        r = func_0031DE10(*(long long *)(a0 + 0x130), *(long long *)(a1));
        r2 = func_003B7FE0(r, *(long long *)(a1 + 8));
        *(long long *)(a0 + 0x128) += r2;
    }
}
