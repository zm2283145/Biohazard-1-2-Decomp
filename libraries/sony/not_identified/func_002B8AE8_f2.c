// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B8AE8_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8AE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_00513DC0 D_00278400
#define _GetFreeEntrySize func_00184918
#define _sceMcFatGetNextClust func_00182B88
#define func_002BB2D0 func_00187390
extern unsigned short D_00513DC0[];
extern int func_002BB2D0(int, unsigned short *, unsigned int, int);
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

/* Counts the unused entries among a directory's n entries, plus the spare place after the last one if there is one. */
// src: SYPHON src/lib/func_002B8AE8.c _GetFreeEntrySize
int _GetFreeEntrySize(int dev, unsigned int cl, int n, int *err) {
    int cnt = 0;
    *err = 0;
    for (;;) {
        int i;
        unsigned short *p;
        if (func_002BB2D0(dev, D_00513DC0, cl, 1) == 0) {
            *err = 0x8101006F;
            return -1;
        }
        for (i = 0, p = D_00513DC0; i < 2; i++, p += 0x100) {
            if (!(*p & 0x8000)) {
                cnt++;
            }
            if (--n == 0) {
                if (i == 0) {
                    cnt++;
                }
                return cnt;
            }
        }
        cl = _sceMcFatGetNextClust(dev, cl, err);
        if (*err) {
            return -1;
        }
        if (cl == 0xFFFFFFFF) {
            return cnt;
        }
        cl &= 0x7FFFFFFF;
    }
}
