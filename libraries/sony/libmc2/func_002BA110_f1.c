// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA110_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA110.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
char * Libc_Strcat__as_strcat(char *, const char *) __asm__("strcat");
extern int strcmp(const char *, const char *);
extern const char D_00223448[];
typedef struct { char cwd[0x898]; } MC2Port;
extern MC2Port D_00268850[];
extern int func_00183D48(int, char *, char *);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);

/* Changes the card's current directory; out, if given, gets the full path. */
// src: SYPHON src/lib/func_002BA110.c _sceMcFatChDir
int _sceMcFatChDir(int idx, char *path, char *out) {
    unsigned short st[0x100];
    char name[0x80];
    int r;
    r = func_00183D48(idx, path, name);
    if (r) return r;
    if (strcmp(name, D_00223448) == 0) {
        Libc_Strcpy__as_strcpy(D_00268850[idx].cwd, name);
        if (out) Libc_Strcpy__as_strcpy(out, name);
        return 0;
    }
    r = _sceMcFatSearchFile(idx, name, st, 0, 0);
    if (r != 0x81010011) return r;
    if (!(st[0] & 0x20)) return 0x81010014;
    Libc_Strcpy__as_strcpy(D_00268850[idx].cwd, name);
    Libc_Strcat__as_strcat(D_00268850[idx].cwd, D_00223448);
    if (out) Libc_Strcpy__as_strcpy(out, name);
    return 0;
}
