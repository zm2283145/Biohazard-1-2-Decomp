// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libdma > func_0019A708.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A708.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_006001D8 ststbl
#define D_006001E8 stdtbl
#define D_006001F8 mfdtbl
#define D_01200B58 sceDmaCurrentEnv
#define func_0019A708 sceDmaPutEnv

typedef struct {
    unsigned char mfd;
    unsigned char sts;
    unsigned char std;
    unsigned char rcyc;
    unsigned short cde;
    unsigned short cpc;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    int rbsize;
} DmaEnv;
extern unsigned char D_006001D8[16];
extern unsigned char D_006001E8[16];
extern unsigned char D_006001F8[16];
extern DmaEnv D_01200B58;

#ifndef VERSION_F2
unsigned char ststbl[16] = {
    0, 0, 0, 3, 0, 1, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
};

unsigned char stdtbl[16] = {
    0, 1, 2, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A708.c func_0019A708
int func_0019A708(DmaEnv *env) {
    int ctrl = *((volatile int *)0x1000E000);
    int pcr = *((volatile int *)0x1000E020);
    int sqwc = *((volatile int *)0x1000E030);
    int rbor = *((volatile int *)0x1000E050);
    int rbsr = *((volatile int *)0x1000E040);
    if (env->mfd >= 10) {
        return -1;
    }
    if (env->sts >= 10) {
        return -2;
    }
    if (env->std >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    ctrl = (ctrl & 0xFFFFFFCF) | (D_006001D8[env->mfd] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (D_006001E8[env->sts] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (D_006001F8[env->std] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= 0xFFFFFFFD;
    }
    pcr = (env->cde << 16) | env->cpc;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (int)env->rbadr;
    rbsr = env->rbsize;
    *((volatile int *)0x1000E000) = ctrl;
    *((volatile int *)0x1000E020) = pcr;
    *((volatile int *)0x1000E030) = sqwc;
    *((volatile int *)0x1000E050) = rbor;
    *((volatile int *)0x1000E040) = rbsr;
    D_01200B58 = *env;
    return 0;
}
