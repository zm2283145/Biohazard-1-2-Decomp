// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetAddr_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027CF38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00504080 D_006B9780
#define D_005040C0 buf

extern char D_00504080[];
extern char D_005040C0[];
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(int, int, int);

/* Asks for the address of the network settings (RPC 100). */
// src: SYPHON src/lib/func_0027CF38.c sceNetcnfifGetAddr
int sceNetcnfifGetAddr(void) {
    int tmp2;

    sceNetcnfifInit();
    tmp2 = sce_call_rpc((int)D_00504080, (int)D_005040C0, 100);
    return tmp2;
}
