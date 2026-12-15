// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002DA8F8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA8F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005E5F40 buf
#define func_002D9D28 sceNetcnfifInit
#define func_002DA8F8 sceNetcnfifAllocWorkarea
#define func_002DB028 sce_call_rpc
#include "http/types_5.h"

extern s32 func_002D9D28(void);
s32 func_002DB028(s32 *, s32 *, s32);
extern char D_006B9780[];
extern char D_005E5F40[];


// src: PES6 src/sdk/netcnfif/func_002DA8F8.c func_002DA8F8
void func_002DA8F8(s32 arg0) {
    s32 *entry;
    int value;
    int *entry2;
    int *entry3;
    func_002D9D28();
    entry2 = &value;
    value = arg0;
    entry3 = entry2;
    *(entry = (s32 *)D_005E5F40) = *entry3;
    ;
    func_002DB028((void *)D_006B9780, (void *)D_005E5F40, 0x65);
}
