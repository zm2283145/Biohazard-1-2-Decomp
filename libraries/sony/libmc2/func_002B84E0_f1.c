// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B84E0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B84E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { unsigned short mode; unsigned short pad; int f4; int f8; int fC; int f10; char pad2[0x2C]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
typedef struct { char pad[0x3C]; int f3C; char pad2[0x144]; } MC2Super;
extern MC2Super D_00211F98[];
extern char D_00223430[];
extern const char D_00223448[];
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern char *_strtok(char *, const char *);
extern int func_00183D48(int, char *, char *);
extern int _GetEntryByPos(int, MC2Dirent *, int, int);
extern int _SearchEntry(int, MC2Dirent *, int *, char *, int, int);

/* Follows a path from the root directory. 0x81010011 means found: *st gets the entry, *x the cluster of its
   directory and *y its place there. */
// src: SYPHON src/lib/func_002B84E0.c _sceMcFatSearchFile
int _sceMcFatSearchFile(int idx, char *path, MC2Dirent *st, int *x, int *y) {
    MC2Dirent buf;
    MC2Dirent dir;
    char name[0x20];
    char full[0x80];
    int pos;
    char *f = full;
    MC2Super *sb = &D_00211F98[idx];
    char *p;
    int last;
    int r;

    r = func_00183D48(idx, path, f);
    if (r) return r;
    last = 0;
    r = _GetEntryByPos(idx, &buf, sb->f3C, 0);
    if (r) return r;
    if (strlen(buf.name) >= 0x20) return 0x81019002;
    if (strcmp(buf.name, D_00223430)) return 0x81019002;
    if (strcmp(f, D_00223448) == 0) {
        *st = buf;
        return 0x81010011;
    }
    p = _strtok(f + 1, D_00223448);
    for (;;) {
        Libc_Strcpy__as_strcpy(name, p);
        p = _strtok(0, D_00223448);
        if (p == 0) last = 1;
        dir = buf;
        r = _SearchEntry(idx, &buf, &pos, name, dir.f10, dir.f4);
        if (buf.mode & 0x2000) return 0x8101000D;
        if (last == 1) goto done;
        if (r) return r == 0x81010002 ? 0x81019FFF : r;
    }
done:
    if (r == 0) {
        if (st) *st = buf;
        if (y) *y = pos;
        if (x) *x = dir.f10;
        return 0x81010011;
    }
    if (r == 0x81010002) {
        *st = dir;
        return 0x81010002;
    }
    return r;
}
