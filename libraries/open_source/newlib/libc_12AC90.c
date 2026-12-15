// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_12AC90.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_12AC90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0012AC90 strtok_r

// src: SYPHON src/lib/libc/libc_12AC90.c func_0012AC90
char *func_0012AC90(char *s, const char *delim, char **lasts) {
    char *spanp;
    int c, sc;
    char *tok;
    if (s == 0 && (s = *lasts) == 0) return 0;
cont:
    c = *s++;
    for (spanp = (char *)delim; (sc = *spanp++) != 0;) {
        if (c == sc) goto cont;
    }
    if (c == 0) {
        *lasts = 0;
        return 0;
    }
    tok = s - 1;
    for (;;) {
        c = *s++;
        spanp = (char *)delim;
        do {
            if ((sc = *spanp++) == c) {
                if (c == 0) s = 0;
                else s[-1] = 0;
                *lasts = s;
                return tok;
            }
        } while (sc != 0);
    }
}
