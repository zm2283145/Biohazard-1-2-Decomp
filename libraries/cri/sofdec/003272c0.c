// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 003272c0.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003272c0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "cri/MpvDec.h"

extern void *getElemInfPtr(void *, int);

// src: GODHAND src/cod/003272c0.c SFH_AnlyElemLayer
int SFH_AnlyElemLayer(void *a0, int a1, int *a2)  {
    int *s2;
    int s0;
    void *s1;
    int v0;
    int v1;
    s2 = a2;
    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (!s1) {
        return 0;
    }
    v0 = chkStmId(s0);
    if (v0 != 0xC0) {
        return 0;
    }
    v1 = *(unsigned char *)((char *)s1 + 0x19);
    if (v1 != 1) {
        return 0;
    }
    v1 = *(unsigned char *)((char *)s1 + 0x1A);
    *s2 = v1;
    return 1;
}
