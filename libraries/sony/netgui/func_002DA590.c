// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002DA590.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA590.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_003B31F8 _f_no_decode
#define D_005E5F40 buf
#define func_002D9D28 sceNetcnfifInit
#define func_002DA590 sceNetcnfifEditEntry
#define func_002DB028 sce_call_rpc
#include "http/m2c.h"

M2C_UNK func_001C7F58__as_strcpy(void *, s32) __asm__("strcpy");
M2C_UNK func_001C7F58__as_strcpy(void *, s32);
extern s32 func_002D9D28(void);
M2C_UNK func_002DB028(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern char D_003B31F8[];
extern char D_006B9780[];
extern char D_005E5F40[];


// src: PES6 src/sdk/netcnfif/func_002DA590.c func_002DA590
void func_002DA590(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *new_var3;
    s8 *new_var;
    char *new_var2;
    func_002D9D28();
    new_var2 = D_005E5F40;
    func_001C7F58__as_strcpy(((void *)new_var2) + 0x10, arg0);
    new_var = ((s8 *)((void *)new_var2)) + 8;
    *((s32 *)new_var) = arg1;
    func_001C7F58__as_strcpy(((void *)D_005E5F40) + 0x110, arg2);
    new_var3 = &arg3;
    func_001C7F58__as_strcpy(((void *)new_var2) - -0x210, *new_var3);
    *((s32 *)(((s8 *)((void *)D_005E5F40)) + 4)) = (s32)(*((s32 *)D_003B31F8));
    func_002DB028((void *)D_006B9780, (void *)new_var2, 4);
}
