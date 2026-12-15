// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > bsafe_misc.c */
/* netdnas: small routines of the BSAFE object layer: its memory pools, the callback that can stop a calculation, and
   bits of its ciphers. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define D_0075EF80 f2_D_0074AD20
#define func_00721B98 f2_func_007110A0
#define func_00723E58 f2_func_00713360
#define func_00732710 f2_func_0071E650
#endif

#include "http/types_5.h"

/* the callback a caller can stop a long calculation with */
typedef struct { s32 (*fn)(void *); void *arg; } Cb;
typedef struct { s32 n; s32 pad; void *entries; } Pool;

extern u8 D_0075EF80[];
extern s32 func_00724048(void *pool, u32 size, void *data, void *destructor);
extern s32 func_00732710(void *a, s32 b, s32 c, void *d, s32 e, s32 f, void *g);
extern void func_00723E58(void *p, s32 wipe);
extern void T_free(void *p);
extern s32 U_MemPoolMalloc(void *pool, s32 size, void **out);
extern void T_memset(void *p, s32 c, u32 n);
extern void func_00721B98(void *a, void *b, void *c);

/* Adds a block of size bytes to a pool, to be wiped and freed with it. */
s32 func_00724030(void *pool, u32 size, void *data) {
    return func_00724048(pool, size, data, 0);
}

/* Adds an object to a pool, to be given to its destructor with it. */
s32 func_00724378(void *pool, void *data, void *destructor) {
    return func_00724048(pool, 0, data, destructor);
}

/* Frees a pool and what it holds, and clears the caller's pointer to it. */
s32 func_00723DC8(Pool **pp) {
    func_00723E58(*pp, 0);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

/* The same, with the second argument of func_00723E58 set. */
s32 func_00723E10(Pool **pp) {
    func_00723E58(*pp, 1);
    T_free((*pp)->entries);
    T_free(*pp);
    *pp = 0;
    return 0;
}

/* Takes size zeroed bytes from a pool. */
s32 func_00723F90(void *pool, s32 size, void **out) {
    s32 r = U_MemPoolMalloc(pool, size, out);

    if (r != 0) {
        return r;
    }
    T_memset(*out, 0, size);
    return 0;
}

/* Runs func_00721B98 for each of the three 0x80-byte parts of p; the first one gets c, the others k again. */
void func_00721EE0(u8 *p, void *k, void *c) {
    func_00721B98(p, k, c);
    func_00721B98(p + 0x80, k, k);
    func_00721B98(p + 0x100, k, k);
}

/* Hands its arguments on to func_00732710 with the sizes 0x400 and the table D_0075EF80. */
void *func_00731960(void *a, s32 b, s32 c, s32 d) {
    return (void *)func_00732710((void *)c, 0x400, d, (u8 *)a + 0xF800, 0x400, b, D_0075EF80);
}

/* Asks the caller's callback, when there is one, whether to stop: 1 to stop, else 0. */
s32 func_007286F0(Cb *p) {
    if (p == 0) {
        return 0;
    }
    return (*p->fn)(p->arg) != 0;
}

/* Combines the 8 bytes at a into those at b with exclusive or, and returns b. */
u8 *func_00740CB8(u8 *a, u8 *b) {
    s32 i;

    for (i = 0; i < 8; i++) {
        b[i] ^= a[i];
    }
    return b;
}
