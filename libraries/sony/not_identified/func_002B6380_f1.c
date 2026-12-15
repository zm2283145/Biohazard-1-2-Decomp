// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6380_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6380.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);

/* Returns whether the last part of a path is shorter than 32 characters. */
// src: SYPHON src/lib/func_002B6380.c isCorrNameSize
int isCorrNameSize(char *s) {
    if (strchr(s, '/')) {
        if (strlen(strrchr(s, '/') + 1) >= 0x20) return 0;
    } else if (strlen(s) >= 0x20) return 0;
    return 1;
}
