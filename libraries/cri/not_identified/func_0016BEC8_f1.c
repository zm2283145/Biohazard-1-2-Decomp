// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -g -fdata-sections
/* FILE 1 ONLY | libraries > cri > not identified > func_0016BEC8_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/cri_cvfs/func_0016BEC8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0016A550 cvFsError
#define func_0016A8B0 getDevice
#define func_0016BEC8 cvFsSetCurVolume
#include "http/types_5.h"
typedef struct {
    u8 pad[0x60];
    s32 (*fn)(void *, s32, s32, s32);
} T;
void * func_001C48E8__as_memset(void *, s32, u32) __asm__("memset");
extern s32 func_0016A8B0(s32);
extern void func_0016A550(const char *);

char D_0021DDC0[40] = "cvFsSetCurVolume #1:illegal device name";

char D_0021DDE8[48] = "cvFsSetCurVolume #2:illegal image handle";

char D_0021DE18[40] = "cvFsSetCurVolume #3:device not found";

/* Makes an image handle the current volume of a device: the device's function gets it with command 1. Returns that
   function's result, or -1. */
// src: PES6 src/middleware/cri/cri_cvfs/func_0016BEC8.c func_0016BEC8
s32 func_0016BEC8(s32 a, s32 b) {
    s32 v[5];
    T *t;
    if (a == 0) {
        func_0016A550(D_0021DDC0 /* "cvFsSetCurVolume #1:illegal device name" */);
        return -1;
    }
    if (b == 0) {
        func_0016A550(D_0021DDE8 /* "cvFsSetCurVolume #2:illegal image handle" */);
        return -1;
    }
    t = (T *)func_0016A8B0(a);
    if (t == 0) {
        func_0016A550(D_0021DE18 /* "cvFsSetCurVolume #3:device not found" */);
        return -1;
    }
    func_001C48E8__as_memset(v, 0, 0x14);
    v[0] = b;
    if (t->fn != 0)
        return t->fn(v, 1, 0, 0);
    return -1;
}
