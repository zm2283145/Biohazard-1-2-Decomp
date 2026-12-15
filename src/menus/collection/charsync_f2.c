/* FILE 2 ONLY | menus > collection > charsync_f2.c */
/* DEMO.BIN, File 2 only: the two unlock flag tests as the list screen calls them, with the answer as a signed byte. */
#include "common.h"

s32 func_005499D0(s32 row, s32 n);
s32 func_00549A20(s32 row, s32 n);

/* Tells whether bit n of a row of the first flag table (flags_f2.c) is set. */
s8 func_00549B10(s32 row, s32 n) {
    return func_005499D0(row, n);
}

/* Tells whether bit n of a row of the second flag table is set. */
s8 func_00549B40(s32 row, s32 n) {
    return func_00549A20(row, n);
}
