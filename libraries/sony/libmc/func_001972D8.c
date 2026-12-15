// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_001972D8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_001972D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00197218 IsT10K
#define func_001972D8 sceScfGetAspect
#define func_0019B1D0 GetOsdConfigParam

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 D_002176D2;
s32 func_00197218(void);
void func_0019B1D0(u32 *);


// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_001972D8.c func_001972D8
s32 func_001972D8(void) {
    u32 cfg[4];
    if (func_00197218() != 0)
        return D_002176D2;
    func_0019B1D0(cfg);
    return (cfg[0] >> 1) & 3;
}
