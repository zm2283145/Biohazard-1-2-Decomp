// cc: ee-gcc2.9-991111 -O2
/* FILE 1 ONLY | libraries > sony > netgui > func_002DA838_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA838.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_003B31F8 _f_no_decode
#define D_005E5F40 buf
#define func_002D9D28 sceNetcnfifInit
#define func_002DA838 sceNetcnfifCheckSpecialProvider
#define func_002DB028 sce_call_rpc
#include "http/types_5.h"

s8 * func_001C7F58__as_strcpy(s8 *, s8 *) __asm__("strcpy");
extern s32 func_002D9D28(void);
extern s32 func_002DB028(void *, void *, s32);

extern s32 D_003B31F8[];
extern char D_006B9780[];
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s8 unk10[0x100];
    s8 unk110[0x100];
} NetcnfifArg;
extern NetcnfifArg D_005E5F40;

/* Checks a network settings file for a special provider (RPC 10). */
// src: PES6 src/sdk/netcnfif/func_002DA838.c func_002DA838
s32 func_002DA838(s8 *arg0, s32 arg1, s8 *arg2) {
    NetcnfifArg *entry;
    func_002D9D28();
    entry = &D_005E5F40;
    func_001C7F58__as_strcpy(entry->unk10, arg0);
    entry->unk8 = arg1;
    func_001C7F58__as_strcpy(entry->unk110, arg2);
    D_005E5F40.unk4 = D_003B31F8[0];
    return func_002DB028(D_006B9780, &D_005E5F40, 0xA);
}
