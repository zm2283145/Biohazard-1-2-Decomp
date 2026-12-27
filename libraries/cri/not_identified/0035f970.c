// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > not identified > 0035f970.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035f970.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_003EE338 sfx_libwork
#define StageBuf_init sfx_InitHn
#define func_0035F970 SFX_Create
#define func_0035FB78 sfx_IsEnoughHnWorkSize
#define func_0035FEF0 SFXZ_Create
#define func_0036CAB0 SFXA_Create
#include "cri/sfxlib.h"
#include "other/StageBuf.h"
#include "cri/globals_2.h"

extern int D_003EE338[];

char D_00223048[48] = "E201194: sfx_InitHn: work size is short.";

char D_00223078[32] = "E201281: SfxZHn: can't create.";

char D_00223098[32] = "E202011: SfxAHn: can't create.";

/* [0] open handle count, [1] number of records */

/* Open an SFX handle: take a free record, check the work size, set the record
 * up over the work buffer and create its Z and A handles. */
// src: GODHAND src/cod/0035f970.c func_0035F970
StageBuf *func_0035F970(int work, int size, int a2, int a3) {
    StageBuf *hn;
    void *zhn;
    void *ahn;

    hn = sfx_SearchFreeHn();
    if (hn == 0)
        return 0;
    if (func_0035FB78(size, a2, a3) != 1) {
        SFXLIB_Error(0, 0, D_00223048);
        return 0;
    }
    StageBuf_init(hn, work, size);
    zhn = func_0035FEF0();
    if (zhn == 0) {
        SFXLIB_Error(0, 0, D_00223078);
        SFX_Destroy((int)hn);
        return 0;
    }
    hn->zhn = zhn;
    ahn = func_0036CAB0();
    if (ahn == 0) {
        SFXLIB_Error(0, 0, D_00223098);
        SFX_Destroy((int)hn);
        return 0;
    }
    D_003EE338[0]++;
    hn->ahn = ahn;
    return hn;
}
