// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > dnas > dnasmsg.c */
/* netdnas: small routines of the DNAS library's message building: each lays one part of a message into a buffer. */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's symbol lists name these routines and variables D_<File 1 address>. */
#define func_006C2E20 D_006C2E20
#define func_006C34A0 D_006C34A0
#define func_006C35A0 D_006C35A0
#define func_006C3688 D_006C3688
#define func_006C5260 D_006C5260
#define func_0072AB00 D_0072AB00
#endif

extern u8 D_00744564[];
void func_006C34A0(u8 *buf);
void func_006C5260(void *a, void *b, u8 *out);
void func_006C2E20(u8 *out);
s32 func_0072AB00(void *a, void *b, void *c, s32 d, void *e);
s32 func_006C35A0(u8 *buf);
s32 func_006C3688(u8 *buf, void *in);
s32 func_006C7B20(s32 arg);

/* Lays out a message part of 0x28 bytes with three routines and returns its size. */
s32 func_006C5388(void *a, void *b, u8 *out) {
    func_006C34A0(out);
    func_006C5260(a, b, out);
    func_006C2E20(out + 4);
    return 0x28;
}

/* Runs func_0072AB00 on the library's data at D_00744564; returns its error, or 0x90 when it succeeds. */
s32 func_006C54D8(s32 arg) {
    u8 *p = D_00744564;
    s32 r = func_0072AB00(p, p + 0x10000, p + 0x10130, arg, p + 0x10100);

    return r < 0 ? r : 0x90;
}

/* Lays two parts one after the other; returns the bytes used. */
s32 func_006C5530(u8 *a, void *b) {
    u8 *p = a + func_006C35A0(a);

    p += func_006C3688(p, b);
    return p - a;
}

/* Stores func_006C7B20's value for arg at 0x24 of the message, where its header keeps the body's length. */
void func_006C55C0(s32 *obj, s32 arg) {
    obj[9] = func_006C7B20(arg);
}
