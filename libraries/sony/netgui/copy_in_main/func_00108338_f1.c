// cc: ee-gcc2.96 -Os -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > netgui > copy in main > func_00108338_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/softkb/func_00108338.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005F76F0 D_0021F5B8
#define func_00108338 PS2RNA_IsOverflow
#define func_0019DBD0 scePrintf
#include "http/m2c.h"

M2C_UNK func_0019DBD0(M2C_UNK *);
extern char D_005F76F0[];

char D_0021F5B8[40] = "PS2RNA_IsOverflow: not implemented\n";

/* PS2RNA_IsOverflow: prints "PS2RNA_IsOverflow: not implemented" and returns 0. */
// src: PES6 src/overlays/ntgui2eu/softkb/func_00108338.c func_00108338
s32 func_00108338(void) {
    func_0019DBD0(((void *)D_005F76F0) /* "PS2RNA_IsOverflow: not implemented\n" */);
    return 0;
}
