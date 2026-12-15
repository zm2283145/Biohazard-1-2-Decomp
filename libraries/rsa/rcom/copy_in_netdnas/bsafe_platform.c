// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > bsafe_platform.c */
/* netdnas: the platform layer under BSAFE: memory fill, copy and compare, a pseudo-random number generator, and the
   SHA-1 starting state. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_0075EF70 f2_D_0074AD10
#define T_memcmp f2_func_00714300
#define func_00728598 f2_func_007144D8
#define func_007285D8 f2_func_00714518
#define func_00728610 f2_func_00714550
#endif

#include "http/types_5.h"

extern u64 D_0075EF70;      /* the generator's state */
extern void func_00728598(void *p, s32 c, u32 n);
extern s32 func_00728610(void *a, void *b, u32 n);
extern s32 func_007285D8(void *p, void *q, u32 n);
extern u64 D_00763448;      /* the state of its second copy */

/* Fills n bytes with c. */
void T_memset(void *p, s32 c, u32 n) {
    if (n != 0) {
        func_00728598(p, c, n);
    }
}

/* Copies n bytes. */
void T_memcpy(void *p, void *q, u32 n) {
    if (n != 0) {
        func_007285D8(p, q, n);
    }
}

/* Compares n bytes; 0 when they are the same. */
s32 T_memcmp(void *a, void *b, u32 n) {
    if (n == 0) {
        return 0;
    }
    return func_00728610(a, b, n);
}

/* Seeds the generator. */
void func_0072E200(u32 v) {
    D_0075EF70 = v;
}

/* The next pseudo-random number, 0 to 0x7FFFFFFF. */
s32 func_0072E218(void) {
    D_0075EF70 = D_0075EF70 * 0x5851F42D4C957F2DUL + 1;
    return (s32)((D_0075EF70 >> 32) & 0x7FFFFFFF);
}

#ifdef VERSION_F1
/* Seeds the second copy of the generator. */
void func_0073E538(u32 v) {
    D_00763448 = v;
}
#endif /* VERSION_F1 */

/* Sets the five words SHA-1 starts with. */
void func_0072FAA8(u32 *c) {
    c[0] = 0x67452301;
    c[1] = 0xEFCDAB89;
    c[2] = 0x98BADCFE;
    c[3] = 0x10325476;
    c[4] = 0xC3D2E1F0;
}

#ifdef VERSION_F1
/* A second copy of func_0072FAA8. */
void func_0073FDE0(u32 *c) {
    c[0] = 0x67452301;
    c[1] = 0xEFCDAB89;
    c[2] = 0x98BADCFE;
    c[3] = 0x10325476;
    c[4] = 0xC3D2E1F0;
}

/* The second generator's next number. */
s32 func_0073E550(void) {
    D_00763448 = D_00763448 * 0x5851F42D4C957F2DUL + 1;
    return (s32)((D_00763448 >> 32) & 0x7FFFFFFF);
}
#endif /* VERSION_F1 */
