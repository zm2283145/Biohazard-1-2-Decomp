// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002DAAE8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002DAAE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define dic_name D_006BA840
#define D_005E7F50 gsd
#define D_005E7F98 gqd
#define func_00105250 GetThreadId
#define func_00109998 sceSifRpcLoop
#define func_002DAA00 sce_callback
#define func_002DAAE8 sce_callback_function
#include "http/m2c.h"

extern void sceSifSetRpcQueue(void *, int);
s32 func_00105250();
M2C_UNK sceSifInitRpc(M2C_UNK);
M2C_UNK sceSifRegisterRpc(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
M2C_UNK func_00109998(M2C_UNK *);
extern char dic_name[];
extern char D_005E7F50[];
extern char D_005E7F98[];
extern char func_002DAA00[];


// src: PES6 src/sdk/netcnfif/func_002DAAE8.c func_002DAAE8
void func_002DAAE8(void) {
    sceSifInitRpc(0);
    sceSifSetRpcQueue(((void *)D_005E7F98), func_00105250());
    sceSifRegisterRpc(((void *)D_005E7F50), 0x80001101, func_002DAA00, ((void *)dic_name), 0, 0, ((void *)D_005E7F98));
    func_00109998(((void *)D_005E7F98));
}
