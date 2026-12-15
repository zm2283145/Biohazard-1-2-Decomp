/* BOTH GAMES | libraries > open source > zlib > infblock.c */
/* NETWK.BIN: zlib 1.1.4's inflate_blocks_reset, which starts the decoding of a block over.
 *
 * zlib 1.1.4, infblock.c. Copyright (C) 1995-2002 Mark Adler. For conditions of distribution and use, see the zlib
 * licence in zlib.h (https://zlib.net/zlib_license.html). Altered: ANSI parameter lists and the types of
 * include/capcom/zlib.h. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/infblock.c. */
#define ZLIB_INTERNAL
#include "capcom/zlib.h"

/* inflate_blocks_reset: frees what the current block holds and starts
 * over at TYPE; *c gets the check value so far. */
// src: MH2 0x00753B50
void inflate_blocks_reset(inflate_blocks_statef *s, z_streamp z, uLongf *c) {
    if (c != Z_NULL)
        *c = s->check;
    if (s->mode == BTREE || s->mode == DTREE)
        ZFREE(z, s->sub.trees.blens);
    if (s->mode == CODES)
        inflate_codes_free(s->sub.decode.codes, z);
    s->mode = TYPE;
    s->bitk = 0;
    s->bitb = 0;
    s->read = s->write = s->window;
    if (s->checkfn != Z_NULL)
        z->adler = s->check = (*s->checkfn)(0L, (const Bytef *)Z_NULL, 0);
}
