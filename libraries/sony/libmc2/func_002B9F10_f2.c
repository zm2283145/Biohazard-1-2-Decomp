// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B9F10_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B9F10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#include "sdk/libmc2.h"
#define D_004AC220 f2_D_00229FD0
#define _SetEntryByPos func_00184770
#define _sceMcFatFlushFatCache func_001829E0
#define _sceMcFatGetDir func_00186208
#define _sceMcFatGetNextClust func_00182B88
#define _sceMcFatSearchFile func_00184320
#define _sceMcFatWriteFatData func_00182C38
#define func_002B8188 func_00184048
#define func_002B9F10 func_00185EB0
#define func_002BAD48 func_00186E48
typedef struct { unsigned char zero,sec,min,hour,day,month; unsigned short year; } MCDate;
typedef struct { unsigned short mode,pad; int size; MCDate created; unsigned int cl; int index; MCDate modified; int f20; char pad24[0x3c]; unsigned char extra; char rest[0x1af]; } MCEnt;
extern const char D_004AC220[];
extern void Libc_Strcpy(char *, char *) __asm__("strcpy");
extern char *Libc_Strcat(char *, const char *) __asm__("strcat");
extern int func_002B8188(int,char*,char*);
extern int _sceMcFatSearchFile(int,char*,MCEnt*,int*,int*);
extern int _sceMcFatGetDir(int,char*,int,int,int,int*);
extern int _SetEntryByPos(int,MCEnt*,int,int);
extern int _sceMcFatWriteFatData(int,unsigned int,unsigned int,int*);
extern unsigned int _sceMcFatGetNextClust(int,unsigned int,int*);
extern int _sceMcFatFlushFatCache(int);
extern int func_002BAD48(int);
extern int func_00183FA0(int);

const char f2_D_00229FD0[32] = {
    47, 42, 0, 0, 0, 0, 0, 0, 115, 99, 101, 77, 99, 50, 95, 115, 101, 109, 97, 95, 115, 117, 98, 115, 0, 0, 0, 0, 0,
    0, 0, 0,
};

/* Deletes a file or an empty directory: marks its entry unused and frees its clusters. */
// src: SYPHON src/lib/func_002B9F10.c func_002B9F10
int func_002B9F10(int dev, char *path) {
    MCEnt st;
    char full[0x80];
    char tmp[0x80];
    int parent, index;
    int cnt;
    int err;
    unsigned int cur, cl;
    err = func_00183FA0(dev);
    if (err) {
        return err;
    }
    err = func_002B8188(dev, path, full);
    if (err) {
        return err;
    }
    err = _sceMcFatSearchFile(dev, full, &st, &parent, &index);
    if (err != 0x81010011) {
        return err;
    }
    if (!(st.mode & 2)) {
        return 0x8101000D;
    }
    if (st.mode & 0x20) {
        Libc_Strcpy(tmp, full);
        Libc_Strcat(tmp, D_004AC220);
        err = _sceMcFatGetDir(dev, tmp, 0, -1, 0, &cnt);
        if (err) {
            return err;
        }
        if (cnt > 2) {
            return 0x8101005A;
        }
    }
    st.mode ^= 0x8000;
    err = _SetEntryByPos(dev, &st, parent, index);
    if (err) {
        return err;
    }
    if (!func_002BAD48(dev)) {
        return 0x8101006F;
    }
    if (st.cl == 0xFFFFFFFF) {
        return 0;
    }
    cl = st.cl;
    while (1) {
        cur = cl;
        cl = _sceMcFatGetNextClust(dev, cur, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFD) {
            break;
        }
        if (!(cl & 0x80000000)) {
            break;
        }
        _sceMcFatWriteFatData(dev, cur, cl ^ 0x80000000, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFF) {
            break;
        }
        cl &= 0x7FFFFFFF;
    }
    if (!_sceMcFatFlushFatCache(dev)) {
        return 0x8101006F;
    }
    if (!func_002BAD48(dev)) {
        return 0x8101006F;
    }
    D_002772C8[dev].unk890 = 0;
    return 0;
}
