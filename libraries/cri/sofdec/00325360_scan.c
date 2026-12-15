// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00325360_scan.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00325360.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "cri/MpvHandle.h"
#include "cri/eeKernel_3.h"

extern int isEffectiveVer();

extern void *getElemInfPtr(int a0, int a1);

extern int isEnableVidFtr(int a0, void *a1);

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DCB0;

typedef struct {
    int field0;
    int field4;
    short field8;
    short fieldA;
    int fieldC;
} CVerData_t_0035DCB0;

// src: GODHAND src/cod/00325360.c SFH_AnlyPketSizLen
int SFH_AnlyPketSizLen(CGObj_t_0035DCB0 *a0, int *a1)  {
    CVerData_t_0035DCB0 *s0;
    int v0;

    /* Outbreak's leaves *a1 alone until it is set */
    s0 = (CVerData_t_0035DCB0 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field8;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DD00;

typedef struct {
    int field0;
    int field4;
    int field8;
    int fieldC;
} CVerData_t_0035DD00;

// src: GODHAND src/cod/00325360.c SFH_AnlyPackSiz
int SFH_AnlyPackSiz(CGObj_t_0035DD00 *a0, int *a1)  {
    CVerData_t_0035DD00 *s0;
    int v0;

    /* Outbreak's leaves *a1 alone until it is set */
    s0 = (CVerData_t_0035DD00 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->fieldC;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035E080;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int field4;
    int field8;
    int fieldC;
    int field10;
} CVerData_t_0035E080;

// src: GODHAND src/cod/00325360.c SFH_AnlyMaxFrmNum
int SFH_AnlyMaxFrmNum(CGObj_t_0035E080 *a0, int *a1)  {
    CVerData_t_0035E080 *s0;
    int v0;

    /* Outbreak's leaves *a1 alone until it is set */
    s0 = (CVerData_t_0035E080 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field10;
    return 1;
}

// src: GODHAND src/cod/00325360.c SFH_AnlyByteRate
int SFH_AnlyByteRate(void *a0, int *a1)  {
    char *s0 = (char *)a0;
    int *s2 = a1;
    char *s1;
    int v0;
    int v1;
    /* Outbreak's leaves the output alone until it is set */
    s1 = *(char **)(s0 + 4) + 0xB0;
    v0 = isEffectiveVer();
    if (v0 == 0) return v0;
    v0 = *(int *)(s0 + 0xC);
    v1 = v0 < 0x6E;
    if (v1) return 0;
    *s2 = *(int *)(s1 + 4);
    return 1;
}

// src: GODHAND src/cod/00325360.c SFH_AnlyFtrExpand
int SFH_AnlyFtrExpand(int a0, int a1, int *a2)  {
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
    *a2 = *(unsigned char *)((char *)s1 + 0x24);
    return 1;
}

// src: GODHAND src/cod/00325360.c SFH_AnlyFtrColType
int SFH_AnlyFtrColType(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x21);
    return 1;
}

// src: GODHAND src/cod/00325360.c SFH_AnlyFtrPicType
int SFH_AnlyFtrPicType(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x22);
    return 1;
}

// src: GODHAND src/cod/00325360.c SFH_AnlyFtrFixFlg
int SFH_AnlyFtrFixFlg(int a0, int a1, int *a2)  {
    int s0;
    int s1;

    /* Outbreak's leaves the output alone until it is set */
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x23) & 1;
    return 1;
}
