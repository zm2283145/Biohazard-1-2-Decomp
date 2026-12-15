// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002DA6B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DA6B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005E5F40 buf
#define func_002D9D28 sceNetcnfifInit
#define func_002DA6B0 sceNetcnfifSetLatestEntry
#define func_002DB028 sce_call_rpc
#include "netgui/netcnf_string_request.h"

// src: PES6 src/sdk/netcnfif/func_002DA6B0.c func_002DA6B0
s32 func_002DA6B0(const char *first, s32 setting, const char *second) {
    return sendNetcnfStringRequest(first, setting, second, 6);
}
