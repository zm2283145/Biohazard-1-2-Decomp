// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 0035e8.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035e8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "cri/include_asm_3.h"
#include "cri/sfxlib.h"
#include "cri/globals_2.h"

extern void *getElemInfPtr(int a0, int a1);

typedef struct Elem {
    char pad0[0x20];
    unsigned char codec;
} Elem;

extern int isEnableVidFtr(int a0, Elem *a1);

// src: GODHAND src/cod/0035e8.c SFH_AnlyFtrFxType
int SFH_AnlyFtrFxType(int a0, int a1, int *a2)  {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    if (*(int *)((char *)a0 + 0xC) < 0xD2) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x27);
    return 1;
}

__attribute__((section(".text.isEnableVidFtr")))
int isEnableVidFtr(int id, Elem *e);
