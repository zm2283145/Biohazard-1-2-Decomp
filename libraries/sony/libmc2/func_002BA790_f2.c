// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BA790_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA790.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define _SetEntryByPos func_00184770
#define _make_path func_00184048
#define _sceMcFatRename func_001868B0
#define _sceMcFatSearchFile func_00184320
#define func_002BAD48 func_00186E48
#define func_002BC788 func_00183FA0
#define isCorrFname func_00182278
#define isCorrNameSize func_00182208
extern int func_002BC788(int);
extern int _make_path(int, char *, char *);
extern int isCorrFname(char *);
extern int isCorrNameSize(char *);
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern char *Libc_Strcpy(char *, const char *) __asm__("strcpy");
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);
extern int _SetEntryByPos(int, unsigned short *, int, int);
extern int func_002BAD48(int);

/* Renames a file or directory; the new name must not exist yet. */
// src: SYPHON src/lib/func_002BA790.c _sceMcFatRename
int _sceMcFatRename(int idx, char *path, char *newname) {
    unsigned short st[0x100];
    char name[0x80];
    char buf[0x80];
    int x, y;
    int r;
    r = func_002BC788(idx);
    if (r) {
        return r;
    }
    r = _make_path(idx, path, name);
    if (r) {
        return r;
    }
    if (strchr(newname, '/')) {
        return 0x81010016;
    }
    Libc_Strcpy(buf, name);
    Libc_Strcpy(strrchr(buf, '/') + 1, newname);
    if (!isCorrFname(newname)) {
        return 0x81010016;
    }
    if (!isCorrNameSize(newname)) {
        return 0x8101005B;
    }
    r = _sceMcFatSearchFile(idx, buf, st, &x, &y);
    if (r != 0x81010002) {
        return r;
    }
    r = _sceMcFatSearchFile(idx, name, st, &x, &y);
    if (r != 0x81010011) {
        return r;
    }
    Libc_Strcpy((char *)st + 0x40, newname);
    r = _SetEntryByPos(idx, st, x, y);
    if (r) {
        return r;
    }
    return func_002BAD48(idx) ? 0 : 0x8101006F;
}
