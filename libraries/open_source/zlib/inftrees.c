/* BOTH GAMES | libraries > open source > zlib > inftrees.c */
/* NETWK.BIN: zlib's fixed Huffman tables, for the browser's PNG images.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z148.c. */
#define fixed_bd D_0023B834
#define fixed_bl D_0023B830

#include "capcom/common_9.h"

/* An entry of a decoding table (zlib's inflate_huft). */
typedef struct {
    u32 what;
    u32 base;
} HuffEntry;

extern u32 fixed_bl;                /* 9 */
extern u32 fixed_bd;                /* 5 */
extern HuffEntry fixed_tl[];
extern HuffEntry fixed_td[];

/* Hands out the fixed tables for lengths and distances and how many bits each looks up at once. */
// src: MH1 0x005ED350
s32 inflate_trees_fixed(u32 *bl, u32 *bd, HuffEntry **tl, HuffEntry **td) {
    *bl = fixed_bl;
    *bd = fixed_bd;
    *tl = fixed_tl;
    *td = fixed_td;
    return 0;
}
