// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B8260_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8260.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_00513DC0 D_00278400
#define D_004AC1B0 D_00229F60
#define D_004AC1B8 D_00229F68
#define _SearchEntry func_001840A8
#define _sceMcFatGetNextClust func_00182B88
#define func_002BB2D0 func_00187390
typedef struct { unsigned short mode; char pad[0x3E]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
extern char D_004AC1B0[];
extern char D_004AC1B8[];
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern int func_002BB2D0(int, void *, int, int);
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

#ifdef NON_MATCHING /* 5 differ: the original keeps the entry count in s5 and the position pointer in s6 (here the other way round); the decl order of all 7 locals was tried */
// src: SYPHON src/lib/func_002B8260.c _SearchEntry
int _SearchEntry(int idx, MC2Dirent *out, int *pos, char *name, unsigned int cl, int n) {
    MC2Dirent buf[2];
    int err = 0;
    int first = 1;
    int k = 0;
    MC2Dirent *e;
    int i;
    /* do/while(0) keeps loop.c from moving the return blocks out of the loop */
    do {
    for (;;) {
        if (!func_002BB2D0(idx, buf, cl, 1)) {
            return 0x8101006F;
        }
        e = buf;
        if (first) {
            first = 0;
            if (strlen(e->name) >= 0x20) {
                break;
            }
            if (strcmp(e->name, D_004AC1B0)) {
                return 0x81019002;
            }
            e++;
            if (strlen(e->name) >= 0x20) {
                return 0x81019002;
            }
            if (strcmp(e->name, D_004AC1B8)) {
                return 0x81019002;
            }
            e = buf;
        }
        for (i = 0; i < 2 && n; i++, e++, k++) {
            if (e->mode & 0x8000) {
                e->name[0x1F] = 0;
                if (strcmp(name, e->name) == 0) {
                    if (out) {
                        *out = *e;
                    }
                    if (pos) {
                        *pos = k;
                    }
                    return 0;
                }
            }
            if (n > 0) {
                n--;
            }
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFF) {
            goto nf;
        }
        cl &= 0x7FFFFFFF;
    }
    return 0x81019002;
    } while (0);
nf:
    return 0x81010002;
}
#endif
