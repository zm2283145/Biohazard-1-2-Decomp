/* FILE 2 ONLY | online > game session > own1_f2.c */
/* File 2's own functions in this overlay (no File 1 twin). A function whose role is unknown keeps its address name. */
#include "common.h"
#include "menu_ver.h"

extern s32 D_0024B538;
extern s32 D_0024B53C;
extern s8 D_0024B540;
extern s8 D_0024B541;
extern s32 D_0024B544;
extern s32 D_008B4C40[];
extern s32 lbShop[];
s32 func_1C17D0(s32);
#ifdef NETFRONT_REGIONAL
extern u16 gMatchClearedRoom[];
#endif
s32 memset(s32 *, s32, s32);

/* Stores two values.
   File 2 only. */
void func_007D4EC0(s8 first, s8 second) {
    D_0024B540 = first;
    D_0024B541 = second;
}

/* Returns the two values func_007D4EC0 stored, each less one.
   File 2 only. */
void func_007D4ED0(s8 *first, s8 *second) {
    *first = D_0024B540 - 1;
    *second = D_0024B541 - 1;
}

/* Passes bits 12 to 15 of flags to func_1C17D0 (0 when they are 8 or more).
   File 2 only. */
void func_007D66D0(s32 flags) {
    u32 mode = (flags & 0xF000) >> 12;

    if (mode >= 8) {
        mode = 0;
    }
    func_1C17D0(mode);
}

/* Clears the lobby shop slots and the buffers beside them.
   File 2 only. */
void MatchPlayer_ClearAll(void) {
    memset(lbShop, 0, JP_WEST_F2(0x90, 0xB0));
    D_0024B53C = 0;
    D_0024B538 = 0;
    memset(D_008B4C40, 0, 0x800);
    D_0024B544 = 0;
    D_0024B540 = 0;
    D_0024B541 = 0;
#ifdef NETFRONT_REGIONAL
    gMatchClearedRoom[0] = 0;
#endif
}
