// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_125660.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125660.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

/* merge_units: end func_00125660 */

/* merge_units: begin func_00125D88 */
// src: SYPHON src/lib/libc/libc_125660.c _mbtowc_r
int _mbtowc_r(void *r, int *pwc, const char *s, unsigned int n, void *state)  {
  int dummy;
  unsigned char *t = (unsigned char *)s;
  if (pwc == 0)
    pwc = &dummy;
  if (s != 0 && n == 0)
    return -1;
  if (s == 0)
    return 0;
  *pwc = (int)*t;
  return (*t != '\0');
}

#ifdef NON_MATCHING
/* Prebuilt Sony/Cygnus PS2 newlib memcpy (0x00107B50 in File 1, 0x00107AB8 in File 2, 44 instructions,
   adjacent to memmove in newlib_2.c): copies 32 bytes via two 128-bit lq/sq pairs, then 8 bytes via ld/sd,
   then trailing bytes. Like memmove in newlib_2.c, neither ee-gcc 2.9-991111 (.align 3 loop nop and unfilled
   beqz slot: 45 instructions) nor ee-gcc 2.96 (R5900 short-loop nop before bne: 45 instructions) reproduces
   the Cygnus libc.a build's exact 44 instructions from C. */
typedef unsigned int size_t;
typedef unsigned int u_int128_t __attribute__((mode(TI)));

#define UNALIGNED(X, Y) (((long)(X) | (long)(Y)) & (sizeof(u_int128_t) - 1))
#define BIGBLOCKSIZE (sizeof(u_int128_t) << 1)
#define LITTLEBLOCKSIZE (sizeof(long))
#define TOO_SMALL(LEN) ((LEN) < BIGBLOCKSIZE)

void *memcpy(void *dst0, const void *src0, size_t len0) {
    char *dst = dst0;
    const char *src = src0;
    u_int128_t *aligned_dst;
    const u_int128_t *aligned_src;
    long *long_dst;
    const long *long_src;
    int len = len0;

    if (!TOO_SMALL(len) && !UNALIGNED(src, dst)) {
        aligned_dst = (u_int128_t *)dst;
        aligned_src = (const u_int128_t *)src;
        while (len >= BIGBLOCKSIZE) {
            *aligned_dst++ = *aligned_src++;
            *aligned_dst++ = *aligned_src++;
            len -= BIGBLOCKSIZE;
        }
        long_dst = (long *)aligned_dst;
        long_src = (const long *)aligned_src;
        while (len >= LITTLEBLOCKSIZE) {
            *long_dst++ = *long_src++;
            len -= LITTLEBLOCKSIZE;
        }
        dst = (char *)long_dst;
        src = (const char *)long_src;
    }
    while (len--) {
        *dst++ = *src++;
    }
    return dst0;
}
#endif

