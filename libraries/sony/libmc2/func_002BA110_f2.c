// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BA110_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA110.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_004AC1C8 D_00229F78
#define D_00513490 D_00277AD0
#define _sceMcFatChDir func_001860E0
#define _sceMcFatSearchFile func_00184320
#define func_002B8188 func_00184048
extern int strcmp(const char *, const char *);
extern void Libc_Strcpy(char *, char *) __asm__("strcpy");
extern char *Libc_Strcat(char *, const char *) __asm__("strcat");
extern const char D_004AC1C8[];
typedef struct { char cwd[0x898]; } MC2Port;
extern MC2Port D_00513490[];
extern int func_002B8188(int, char *, char *);
extern int func_00183FA0(int);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);

/* Changes the card's current directory; out, if given, gets the full path. */
// src: SYPHON src/lib/func_002BA110.c _sceMcFatChDir
int _sceMcFatChDir(int idx, char *path, char *out) {
    unsigned short st[0x100];
    char name[0x80];
    int r;
    r = func_002B8188(idx, path, name);
    if (r) {
        return r;
    }
    if (strcmp(name, D_004AC1C8) == 0) {
        Libc_Strcpy(D_00513490[idx].cwd, name);
        if (out) {
            Libc_Strcpy(out, name);
        }
        return 0;
    }
    r = func_00183FA0(idx);
    if (r) {
        return r;
    }
    r = _sceMcFatSearchFile(idx, name, st, 0, 0);
    if (r != 0x81010011) {
        return r;
    }
    if (!(st[0] & 0x20)) {
        return 0x81010014;
    }
    Libc_Strcpy(D_00513490[idx].cwd, name);
    Libc_Strcat(D_00513490[idx].cwd, D_004AC1C8);
    if (out) {
        Libc_Strcpy(out, name);
    }
    return 0;
}
