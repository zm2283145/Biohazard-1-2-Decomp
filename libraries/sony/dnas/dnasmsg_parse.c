// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > dnas > dnasmsg_parse.c */
/* netdnas: three routines of the DNAS library's messages. The first two read messages, the third builds a message part.
   -0x6A is the library's "bad message" result. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_007547E8 f2_D_007405E8
#define func_006C2B08 f2_func_006B2240
#define func_006C2F20 f2_func_006B2658
#define func_006C3020 f2_func_006B2758
#define func_006C3100 f2_func_006B2838
#define func_006C6A40 f2_func_006B6178
#define func_006C6B30 f2_func_006B6268
#define func_006C6C90 f2_func_006B63C8
#define func_0072A430 f2_func_00716370
#define func_0072ADA8 f2_func_00716CE8
#define func_0072AEC0 f2_func_00716E00
#define func_0072B0C0 D_0072B0C0
#endif

#include "http/types_5.h"

extern s32 D_007547E8;
extern u8 D_00744564[];
extern s32 func_006C29C8(u8 *out);
extern s32 func_006C2B08(u8 *p);
extern void func_006C2F20(u8 *p);
extern s32 func_006C3020(u8 *buf);
extern s32 func_006C3100(u8 *buf);
extern s32 func_006C6A40(u8 *msg);
extern s32 func_006C6B30(s32 kind, s32 b, u8 *msg);
extern s32 func_006C6C90(u8 *msg);
extern u32 func_006C7B20(u32 v);
extern s32 func_0072A430(void *a, void *b);
extern s32 func_0072ADA8(u8 *p);
extern s32 func_0072AEC0(u8 *p);
extern s32 func_0072B0C0(void);

/* Checks a message's header; returns its size, 0x28, and through outLen the length of the body it announces. */
s32 func_006C6D80(s32 kind, s32 b, u32 *outLen, u8 *msg, s32 *flag) {
    s32 r;

    if (func_006C6A40(msg) < 0) {
        return -0x6A;
    }
    r = func_006C6B30(kind, b, msg);
    if (r < 0) {
        return -0x6A;
    }
    if (r == 0) {
        *flag = 1;
    }
    if (kind == 5) {
        func_006C2F20(msg + 4);
    } else if (func_006C6C90(msg) < 0) {
        return -0x6A;
    }
    *outLen = func_006C7B20(*(u32 *)(msg + 0x24));
    return 0x28;
}

/* Measures a message's parts; returns their length, or -0x6A when it is not len. */
s32 func_006C6E50(u8 *buf, s32 len) {
    s32 r;
    u8 *p;

    r = func_0072B0C0();
    if (r < 0) {
        return r;
    }
    p = buf;
    if (r != 0) {
        if ((D_007547E8 & 1) == 0) {
            p = buf + func_006C3020(buf);
        }
    }
    p = p + func_006C3100(p);
    return (len == p - buf) ? (s32)(p - buf) : -0x6A;
}

/* Builds a message part: two small parts, a 0x100-byte block that func_0072A430 makes in the library's data, and two
   more parts when func_0072B0C0 says so. Returns its length, or an error. */
s32 func_006C53E8(u8 *buf) {
    u8 *p;
    s32 n;
    u32 i;
    u8 empty;
    u8 *src;
    u8 *base;

    p = buf + func_006C29C8(buf);
    p += func_006C2B08(p);
    base = D_00744564;
    src = base + 0x10000;
    n = func_0072A430(D_00744564, src);
    if (n < 0) {
        return n;
    }
    for (i = 0; i < 0x100; i++) {
        p[i] = src[i];
    }
    p += n;
    n = func_0072B0C0();
    if (n < 0) {
        empty = 0;
        return func_006C3020(&empty);
    }
    if (n > 0 && !(D_007547E8 & 1)) {
        n = func_0072ADA8(p);
        if (n < 0) {
            return n;
        }
        p += n;
        n = func_0072AEC0(p);
        if (n < 0) {
            return n;
        }
        p += n;
    }
    return p - buf;
}
