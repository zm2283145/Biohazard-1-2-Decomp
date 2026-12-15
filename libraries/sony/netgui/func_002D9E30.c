// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > netgui > func_002D9E30.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/netcnfif/func_002D9E30.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005E5F40 buf
#define func_002D9D28 sceNetcnfifInit
#define func_002D9E30 sceNetcnfifDeleteCallbackThread
#define func_002DAC08 sce_delete_callback_thread
#include "http/m2c.h"

extern s32 func_002D9D28(void);
extern void func_002DAC08(s32);
extern int sceSifCallRpc(void *, int, unsigned int, void *, int, void *, int, void *, void *);
extern char D_006B9780[];
extern char D_005E5F40[];


// src: PES6 src/sdk/netcnfif/func_002D9E30.c func_002D9E30
s32 func_002D9E30(s32 arg0) {
    s32 temp_v0;

    func_002DAC08(arg0);
    func_002D9D28();
    temp_v0 = sceSifCallRpc(((void *)D_006B9780), 0xF, 0U, ((void *)D_005E5F40), 0x1000, ((void *)D_005E5F40), 0x1000, NULL, NULL);
    if (temp_v0 < 0)
        return temp_v0;
    return 0;
}
