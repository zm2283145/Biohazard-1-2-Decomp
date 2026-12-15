// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifFreeWorkarea.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/main/func_0027CFB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00504080 D_006B9780
#define D_005040C0 buf

#include "libgcc/types_7.h"

extern char D_00504080[];
extern char D_005040C0[];
extern int sceNetcnfifInit(void);
extern int sce_call_rpc(void*, void*, int);

// src: SYPHON src/main/func_0027CFB0.c sceNetcnfifFreeWorkarea
int sceNetcnfifFreeWorkarea(void) {
    sceNetcnfifInit();
    return sce_call_rpc(D_00504080, D_005040C0, 102);
}
