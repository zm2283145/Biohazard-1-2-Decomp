// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002DAC08.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DAC08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005E7F50 gsd
#define D_005E7F98 gqd
#define func_00105170 DeleteThread
#define func_001051B0 TerminateThread
#define func_00109650 sceSifRemoveRpc
#define func_001096E8 sceSifRemoveRpcQueue
#define func_002DAC08 sce_delete_callback_thread
#include "http/types_5.h"
extern u8 D_005E7F50[];
extern u8 D_005E7F98[];
void func_00109650(void *, void *);
void func_001096E8(void *);
void func_001051B0(s32);
void func_00105170(s32);

// src: PES6 src/sdk/netcnfif/func_002DAC08.c func_002DAC08
void func_002DAC08(s32 a) { func_00109650(D_005E7F50, D_005E7F98); func_001096E8(D_005E7F98); func_001051B0(a); func_00105170(a); }
