// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifGetAddr_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_0027CF38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00504080 D_006B9780
#define D_005040C0 buf
#define sceNetcnfifGetAddr func_005C6300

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
