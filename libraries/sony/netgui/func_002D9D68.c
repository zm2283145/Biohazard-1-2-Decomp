// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002D9D68.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002D9D68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005E5F40 buf
#define func_001051F0 ChangeThreadPriority
#define func_002D9D28 sceNetcnfifInit
#define func_002D9D68 sceNetcnfifCreateCallbackThread
#define func_002DAB58 sce_create_callback_thread
#define func_002DAC08 sce_delete_callback_thread
#include "http/m2c.h"

extern void func_002DAC08(s32);
extern int sceSifCallRpc(void *, int, unsigned int, void *, int, void *, int, void *, void *);
M2C_UNK func_001051F0(s32, s32);
M2C_UNK func_002D9D28();
s32 func_002DAB58(s32 *, M2C_UNK, M2C_UNK, s32);
extern char D_006B9780[];
extern char D_005E5F40[];


// src: PES6 src/sdk/netcnfif/func_002D9D68.c func_002D9D68
s32 func_002D9D68(s32 *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;

    if (arg0 == NULL) {
        return -0x65;
    }
    temp_v0_2 = func_002DAB58(arg0, arg1, arg2, 1);
    var_v0 = -1;
    if (temp_v0_2 >= 0) {
        func_002D9D28();
        { s32 *p = (s32 *)D_005E5F40; s32 v = *arg0; p[2] = v; }
        temp_v0 = sceSifCallRpc(((void *)D_006B9780), 0xB, 0U, ((void *)D_005E5F40), 0x1000, ((void *)D_005E5F40), 0x1000, NULL, NULL);
        if (temp_v0 < 0) {
            func_002DAC08(temp_v0_2);
            return temp_v0;
        }
        func_001051F0(temp_v0_2, arg3);
        var_v0 = temp_v0_2;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
