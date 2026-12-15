// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BA950_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186510.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern int func_00183D48(int, int, char *);
extern int _sceMcFatSearchFile(int, char *, char *, int, int);
extern int _GetFreeEntrySize(int, int, int, int *);

/* Returns how many unused entries a directory has. */
// src: SYPHON src/lib/func_00186510.c func_00186510
int func_00186510(int a, int b) {
    char buf[0x200];
    char name[0x80];
    int err;
    int v;
    err = func_00183D48(a, b, name);
    if (err) return err;
    err = _sceMcFatSearchFile(a, name, buf, 0, 0);
    if (err != 0x81010011) return err;
    if (!(*(unsigned short *)buf & 0x20)) return 0x81010014;
    v = _GetFreeEntrySize(a, *(int *)(buf + 0x10), *(int *)(buf + 4), &err);
    return err ? err : v;
}
