/* BOTH GAMES | libraries > open source > zlib > infutil.c */
/* NETWK.BIN: zlib 1.1.4's copy out of the inflate window, and its checksum.
 *
 * zlib 1.1.4, infutil.c and adler32.c. Copyright (C) 1995-2002 Mark Adler. For conditions of distribution and use, see
 * the zlib licence in zlib.h (https://zlib.net/zlib_license.html). Altered: ANSI parameter lists and the types of
 * include/capcom/zlib.h. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/infutil.c. */
#define ZLIB_INTERNAL
#include "capcom/zlib.h"

/* inflate_flush: copies as much as possible from the sliding window to
 * the output area. */
// src: MH2 0x00757010
int inflate_flush(inflate_blocks_statef *s, z_streamp z, int r) {
    uInt n;
    Bytef *p;
    Bytef *q;

    /* local copies of source and destination pointers */
    p = z->next_out;
    q = s->read;

    /* compute number of bytes to copy as far as end of window */
    n = (uInt)((q <= s->write ? s->write : s->end) - q);
    if (n > z->avail_out) {
        n = z->avail_out;
    }
    if (n && r == Z_BUF_ERROR) {
        r = Z_OK;
    }

    /* update counters */
    z->avail_out -= n;
    z->total_out += n;

    /* update check information */
    if (s->checkfn != Z_NULL) {
        z->adler = s->check = (*s->checkfn)(s->check, q, n);
    }

    /* copy as far as end of window */
    zmemcpy(p, q, n);
    p += n;
    q += n;

    /* see if more to copy at beginning of window */
    if (q == s->end) {
        /* wrap pointers */
        q = s->window;
        if (s->write == s->end) {
            s->write = s->window;
        }

        /* compute bytes to copy */
        n = (uInt)(s->write - q);
        if (n > z->avail_out) {
            n = z->avail_out;
        }
        if (n && r == Z_BUF_ERROR) {
            r = Z_OK;
        }

        /* update counters */
        z->avail_out -= n;
        z->total_out += n;

        /* update check information */
        if (s->checkfn != Z_NULL) {
            z->adler = s->check = (*s->checkfn)(s->check, q, n);
        }

        /* copy */
        zmemcpy(p, q, n);
        p += n;
        q += n;
    }

    /* update pointers */
    z->next_out = p;
    s->read = q;

    /* done */
    return r;
}

#define BASE 65521L
#define NMAX 5552
#define DO1(buf,i)  {s1 += buf[i]; s2 += s1;}
#define DO2(buf,i)  DO1(buf,i); DO1(buf,i+1);
#define DO4(buf,i)  DO2(buf,i); DO2(buf,i+2);
#define DO8(buf,i)  DO4(buf,i); DO4(buf,i+4);
#define DO16(buf)   DO8(buf,0); DO8(buf,8);

/* adler32: the check value of len bytes at buf, added to the one so far; 1, the start value, without a buffer. */
// src: MH2 0x007539B0 (the code of adler32)
uLong adler32(uLong adler, const Bytef *buf, uInt len) {
    MWCC_ULONG s1 = adler & 0xffff;
    MWCC_ULONG s2 = (adler >> 16) & 0xffff;
    int k;

    if (buf == Z_NULL) {
        return 1L;
    }

    while (len > 0) {
        k = len < NMAX ? len : NMAX;
        len -= k;
        while (k >= 16) {
            DO16(buf);
            buf += 16;
            k -= 16;
        }
        if (k != 0) {
            do {
                s1 += *buf++;
                s2 += s1;
            } while (--k);
        }
        s1 %= BASE;
        s2 %= BASE;
    }
    return (s2 << 16) | s1;
}
