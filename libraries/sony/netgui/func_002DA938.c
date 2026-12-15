// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | libraries > sony > netgui > func_002DA938.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA938.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005E5F00 D_006B9780
#define D_005E5F40 buf
#define func_002D9D28 sceNetcnfifInit
#define func_002DB028 sce_call_rpc
#include "http/m2c.h"
M2C_UNK func_002D9D28();
M2C_UNK func_002DB028(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern char D_005E5F00[];
extern char D_005E5F40[];


// src: PES6 src/sdk/netcnfif/func_002DA938.c func_002DA938
void sceNetcnfifFreeWorkarea(void) {
    func_002D9D28();
    func_002DB028(((void *)D_005E5F00), ((void *)D_005E5F40), 0x66);
}
