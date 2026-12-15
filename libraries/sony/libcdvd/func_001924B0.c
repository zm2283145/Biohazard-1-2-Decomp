// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > sony > libcdvd > func_001924B0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libcdvd/checkModelVersion.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005FEBF8 D_0021A238
#define func_001A0270 sceOpen
#define func_001A0500 sceClose
#define func_001A08B8 sceRead
#define func_001AD6F8 atoi
#include "http/types_5.h"

extern s32 func_001A0270(void *, s32);
extern s32 func_001A08B8(s32, void *, s32);
extern void func_001A0500(s32);
extern s32 func_001AD6F8(void *);
extern u8 D_005FEBF8[];


// src: PES6 src/overlays/ntgui2eu/sdk/libcdvd/checkModelVersion.c checkModelVersion
s32 checkModelVersion(void) {
    s8 buf[0x100];
    s8 *p;
    s32 fd;
    u32 i;
    s8 c;

    fd = func_001A0270(D_005FEBF8, 1);
    if (fd < 0) {
        return -1;
    }
    i = 0;
    p = buf;
    while (i < 0x100) {
        func_001A08B8(fd, p, 1);
        c = *p;
        p++;
        if (c == 0) {
            break;
        }
        i++;
    }
    func_001A0500(fd);
    return 0x1315670 < func_001AD6F8(buf + (i - 9));
}
