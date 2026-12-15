/* FILE 2 ONLY | menus > collection > flags_f2.c */
/* DEMO.BIN, File 2 only: bit tables and records kept in main's work, read and changed bit by bit. */
#include "common.h"

extern u32 D_003130D8[][5];     /* 0xA0 flags per row */
extern u32 D_0031313C[][5];
extern u32 D_00311D80[][2];
extern u32 D_00311D58[];

/* A row's records (0x964 bytes): sixteen blocks of 0x90 bytes. */
typedef union {
    u16 v[0x48];
    struct {
        u16 unk0[0x14];
        u16 entry[13][4];   /* 0x28 */
    } e;
} RecordBlock;

typedef struct {
    RecordBlock block[16];
    u8 unk900[0x964 - 0x900];
} RecordRow;

extern RecordRow D_00311E20[];

/* Tells whether bit n of a row of the first flag table is set. */
s32 func_005499D0(s32 row, s32 n) {
    u32 w = D_003130D8[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Tells whether bit n of a row of the second flag table is set. */
s32 func_00549A20(s32 row, s32 n) {
    u32 w = D_0031313C[row][n / 32];

    return (w & (1 << (n & 0x1F))) != 0;
}

/* Sets bit n of a row of the second flag table. */
void func_00549A70(s32 row, s32 n) {
    D_0031313C[row][n / 32] |= 1 << (n & 0x1F);
}

/* Clears bit n of a row of the second flag table. */
void f2_func_00549AC0(s32 row, s32 n) {
    D_0031313C[row][n / 32] &= ~(1 << (n & 0x1F));
}

/* Returns bit n of a row of the third flag table. */
u32 func_00551700(s32 row, s32 n) {
    u32 w = D_00311D80[row][n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Returns a halfword from a flag record, picked by row, block, entry and index. */
u16 func_00551740(s32 row, s32 block, s32 i, s32 k) {
    return D_00311E20[row].block[block].e.entry[i][k];
}

/* Returns a value from a flag record, picked by row, block and index. */
u16 func_00551780(s32 row, s32 block, s32 i) {
    return D_00311E20[row].block[block].v[i];
}

/* Returns bit n of a flag array. */
u32 func_005517C0(s32 n) {
    u32 w = D_00311D58[n / 32];

    return w & (1 << (n % 32));
}
