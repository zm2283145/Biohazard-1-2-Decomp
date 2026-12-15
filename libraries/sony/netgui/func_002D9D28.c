// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002D9D28.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002D9D28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005E5F40 buf
#define func_002D9C80 sceNetcnfifSetup
#define func_002D9D28 sceNetcnfifInit
void func_001C48E8__as_memset(void *, int, int) __asm__("memset");
extern char D_005E5F40[];
int func_002D9C80(void);
void func_001C48E8__as_memset(void *, int, int);


// src: PES6 src/sdk/netcnfif/func_002D9D28.c func_002D9D28
int func_002D9D28(void) {
    int result = func_002D9C80();

    func_001C48E8__as_memset(D_005E5F40, 0, 0x310);
    return result;
}
