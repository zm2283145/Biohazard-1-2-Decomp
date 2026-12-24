/* FILE 2 ONLY | online > disc check > inetdnas_f2.c */
/* INSDNAS.BIN (File 2): the steps of the DNAS installer, one per call. */
#include "common.h"

extern s32 D_0024B508;
extern s32 D_0024B50C;

s32 func_006C97A0(void);
void func_006C97D0(void);
s32 func_006C97E8(void *arg0, void *arg1, s32 *size);
s32 func_006CF888(void *arg0, void *arg1, s32 *size);
s32 func_006CF8D8(void *arg0, s32 size);
s32 func_006CA128(s32 arg0, s32 size);

/* The last result of the steps below.
   File 2 only. */
s32 func_006AF080(void) {
    return D_0024B50C;
}

/* One step per call: sets up with func_006C97A0, gets the data with func_006CF888 into arg3 and arg2 (refused
   when longer than `limit`), hands it to func_006CF8D8, then closes. The data's size once done, -1 after a failure,
   0 otherwise.
   File 2 only. */
s32 func_006AF090(s8 *step, s32 unused, void *arg2, void *arg3, s32 limit) {
    switch (*step) {
    case 0:
        *step = 10;
        D_0024B508 = 0;
        D_0024B50C = func_006C97A0();
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 10:
        (*step)++;
        D_0024B50C = func_006CF888(arg3, arg2, &D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        } else if (limit < D_0024B508) {
            *step = 99;
        }
        break;
    case 11:
        *step = 15;
        D_0024B50C = func_006CF8D8(arg3, D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 15:
        *step = 100;
        func_006C97D0();
        break;
    case 99:
        *step = 0;
        func_006C97D0();
        return -1;
    case 100:
        *step = 0;
        return D_0024B508;
    }
    return 0;
}

/* The same steps with func_006C97E8 and func_006CA128.
   @bug: step 11 passes `handle`, which nothing sets.
   File 2 only. */
s32 func_006AF1D0(s8 *step, s32 unused, void *arg2, void *arg3, s32 limit) {
    /* match: volatile; otherwise the read of the unset local is dropped */
    volatile s32 handle;

    switch (*step) {
    case 0:
        *step = 10;
        D_0024B508 = 0;
        D_0024B50C = func_006C97A0();
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 10:
        (*step)++;
        D_0024B50C = func_006C97E8(arg3, arg2, &D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        } else if (limit < D_0024B508) {
            *step = 99;
        }
        break;
    case 11:
        *step = 15;
        /* match: the game loads the unset local from its stack slot, so it lived in memory: proven from its code.
           Read here through a cast of its own address, the smallest form that does it (lead ruling 2026-12-24);
           the original's spelling (a cast, a union or a volatile) is not known. */
        D_0024B50C = func_006CA128(*(s32 *)&handle, D_0024B508);
        if (D_0024B50C < 0) {
            *step = 99;
        }
        break;
    case 15:
        *step = 100;
        func_006C97D0();
        break;
    case 99:
        *step = 0;
        func_006C97D0();
        return -1;
    case 100:
        *step = 0;
        return D_0024B508;
    }
    return 0;
}
