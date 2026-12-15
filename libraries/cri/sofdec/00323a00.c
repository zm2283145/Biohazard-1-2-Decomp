// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00323a00.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00323a00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "cri/criStm.h"
#include "cri/globals_2.h"

extern void *getElemInfPtr(void *a, int b);

// src: GODHAND src/cod/00323a00.c SFH_AnlyElemChNum
int SFH_AnlyElemChNum(void *a0, int a1, int *a2)  {
    int s0;
    void *s1;
    int r;

    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (!s1)
        return 0;
    r = chkStmId(s0);
    if (r != 0xC0)
        return 0;
    *a2 = *(unsigned char *)((char *)s1 + 0x1B);
    return 1;
}

// src: GODHAND src/cod/00323a00.c SFH_AnlyElemSmpHz
int SFH_AnlyElemSmpHz(int a0, int a1, int *a2)  {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (chkStmId(s0) != 0xC0) {
        return 0;
    }
    *a2 = *(int *)((char *)s1 + 0x1C);
    return 1;
}

__attribute__((section(".text.sfmps_CopyElemOutSj")))
int sfmps_CopyElemOutSj(int a0, int (*a1)(int, int), int a2, int a3, int a4, int a5);

// src: GODHAND src/cod/00323a00.c SFH_AnlyElemCodecAud
int SFH_AnlyElemCodecAud(int a0, int a1, int *a2)  {
    int s0;
    int s1;
    int v0;
    int v1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (!s1) {
        return 0;
    }
    v0 = chkStmId(s0);
    v1 = 0xC0;
    if (v0 != v1) {
        return 0;
    }
    v1 = ((unsigned char *)s1)[25];
    *a2 = v1;
    return 1;
}

// src: GODHAND src/cod/00323a00.c SFH_AnlyElemCodecVid
int SFH_AnlyElemCodecVid(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (chkStmId(s0) != 0xE0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x19);
    return 1;
}

// src: GODHAND src/cod/00323a00.c SFH_AnlyElemPicRate
int SFH_AnlyElemPicRate(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (chkStmId(s0) != 0xE0) {
        return 0;
    }
    *a2 = getPicRate(*(unsigned char *)((char *)s1 + 0x1F));
    return 1;
}

// src: GODHAND src/cod/00323a00.c SFH_AnlyElemBitRate
int SFH_AnlyElemBitRate(int a0, int a1, int *a2)  {
    void *s1;
    int s0;
    int v1;
    int a0t;
    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (chkStmId(s0) != 0xE0) {
        return 0;
    }
    v1 = (unsigned short)(*(unsigned short *)((char *)s1 + 0x1A));
    a0t = v1 ^ 0xFFFF;
    v1 = a0t ? v1 : 0;
    *a2 = v1;
    return 1;
}
