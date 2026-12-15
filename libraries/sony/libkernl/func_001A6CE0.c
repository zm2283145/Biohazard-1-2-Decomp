// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > func_001A6CE0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libkernel/func_001A6CE0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005CBBC0 tlbsrc
#define D_005CBF38 _kExecArg
#define func_0019B3A0 FlushCache
#define func_001A6CC0 GetEntryAddress
#define func_001A6CD0 setup
#define func_001A6CE0 InitTLBFunctions

extern struct Pair { int reg; int value; };
extern struct Pair D_001EC708[8];
extern char D_005CBBC0[];
extern int D_005CBF38;
extern void func_001A6CD0(int, int);
extern void Copy_kernel_wrapper_candidate_0011CBE0(unsigned int, void *, int);
extern void func_0019B3A0(int);
extern int func_001A6CC0(int);

// src: PES6 src/overlays/ntgui2eu/sdk/libkernel/func_001A6CE0.c func_001A6CE0
void func_001A6CE0(void) {
    unsigned int i = 3;
    struct Pair *base = D_001EC708;
    struct Pair *p;
    func_001A6CD0(base[0].reg, base[0].value);
    Copy_kernel_wrapper_candidate_0011CBE0(0x80075000U, D_005CBBC0, 0x330);
    func_0019B3A0(0);
    func_0019B3A0(2);
    func_001A6CD0(base[1].reg, base[1].value);
    func_001A6CD0(base[2].reg, base[2].value);
    p = base + 3;
    do {
        int v = func_001A6CC0(p->reg);
        i++;
        func_001A6CD0(p->reg, v);
        p++;
    } while (i < 8);
    D_005CBF38 = func_001A6CC0(3);
}
