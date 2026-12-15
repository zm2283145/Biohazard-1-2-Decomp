// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002BB188_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB188.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_0048BD90 D_00216018
#define D_005141C0 D_00278800
#define func_002BACB8 func_00186DC8
#define func_002BB188 func_00187250
typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
typedef struct { char pad0[0x2A]; unsigned short m; unsigned short n; char pad2E[6]; int base; char pad38[0x14C]; } Info;
extern R D_005141C0[];
extern Info D_0048BD90[];
extern void *memcpy(void *, const void *, unsigned int);
extern int func_002BACB8(int, char *, int, int);

/* Reads one cluster, from the write cache when it is there. */
// src: SYPHON src/lib/func_002BB188.c func_002BB188
int func_002BB188(int i, char *dst, int blk) {
    Info *p = &D_0048BD90[i];
    int sec = blk + p->base;
    if (sec >= D_005141C0[i].a && sec < D_005141C0[i].a + D_005141C0[i].c) {
        memcpy(dst, D_005141C0[i].d + (sec - D_005141C0[i].a) * 0x400, 0x400);
        return 1;
    }
    return func_002BACB8(i, dst, sec, 1);
}
