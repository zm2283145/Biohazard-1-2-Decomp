// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libdma > func_0019A628.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005CAB10 dch
#define D_006001B0 isclr
#define func_0019A5C8 memclr
#define func_0019A628 sceDmaReset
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
typedef struct DmaChan {
    volatile int chcr;
    int pad0[3];
    int madr;
    int pad1[3];
    int qwc;
    int pad2[3];
    int tadr;
} DmaChan;
extern void func_0019A5C8(void *p, int n);
extern DmaChan *D_005CAB10[10];
extern int D_006001B0[10];
extern int func_0019A708(DmaEnv *env);

int isclr[10] = {
    1, 1, 1, 1, 1, 0, 0, 0, 1, 1,
};

// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c func_0019A628
int func_0019A628(int mode) {
    DmaEnv env;
    int old;
    int i;
    old = (*((volatile int *)0x1000E000)) & 1;
    for (i = 0; i < 10; i++) {
        if (D_006001B0[i] != 0) {
            int *ch = (int *)D_005CAB10[i];
            ch[0x00 / 4] = 0;
            ch[0x30 / 4] = 0;
            ch[0x10 / 4] = 0;
            ch[0x50 / 4] = 0;
            ch[0x40 / 4] = 0;
            ch[0x80 / 4] = 0;
        }
    }

    *((volatile int *)0x1000E010) = 0xFF1F;
    *((int *)((volatile int *)0x1000E010)) = (*((volatile int *)0x1000E010)) & 0xFF1F0000;
    func_0019A5C8(&env, 0x14);
    func_0019A708(&env);
    if (mode == 1) {
        *((volatile int *)0x1000E000) = (*((volatile int *)0x1000E000)) | 1;
    }
    return old;
}
