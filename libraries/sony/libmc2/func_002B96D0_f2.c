// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B96D0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B96D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_00513DC0 D_00278400
#define _sceMcFatGetNextClust func_00182B88
#define _sceMcFatReadFile func_001856C8
#define _sceMcFatSearchFile func_00184320
#define func_002B8188 func_00183FA0
#define func_002B8188b func_00184048
#define func_002BB2D0 func_00187390
/* _sceMcFatReadFile: libmc2 file read (read len bytes at off from path into buf). */
typedef struct { unsigned short mode; unsigned short pad; int size; int f8; int fC; int cl; char pad2[0x1EC]; } MC2Dirent;
extern char D_00513DC0[];
extern void *memcpy(void *, const void *, unsigned int);
extern int func_002B8188(int);
extern int func_002B8188b(int, char *, char *);
extern int _sceMcFatSearchFile(int, char *, MC2Dirent *, int *, int *);
extern int func_002BB2D0(int, void *, unsigned int, int);
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

/* Reads part of a file; len 0 reads to its end. Returns the number of bytes, or an error. */
// src: SYPHON src/lib/func_002B96D0.c _sceMcFatReadFile
int _sceMcFatReadFile(int idx, char *path, char *buf, int off, int len) {
    MC2Dirent st;
    char full[0x80];
    int err;
    int r;
    int total;
    unsigned int cl;

    r = func_002B8188(idx);
    if (r) {
        return r;
    }
    r = func_002B8188b(idx, path, full);
    if (r) {
        return r;
    }
    r = _sceMcFatSearchFile(idx, full, &st, 0, 0);
    if (r != 0x81010011) {
        return r;
    }
    if (!(st.mode & 1)) {
        return 0x8101000D;
    }
    if (st.mode & 0x2000) {
        return 0x8101000D;
    }
    if (st.mode & 0x20) {
        return 0x81010002;
    }
    if (st.size < off) {
        return 0x81010016;
    }
    if (len == 0) {
        len = st.size - off;
    }
    if (st.size < len + off) {
        len = st.size - off;
    }
    cl = st.cl;
    total = len;
    while (len) {
        if (off < 0x400) {
            err = func_002BB2D0(idx, D_00513DC0, cl, 1);
            if (!err) {
                return 0x8101006F;
            }
            if (0x400 - off < len) {
                memcpy(buf, D_00513DC0 + off, 0x400 - off);
                buf += 0x400 - off;
                len += off - 0x400;
                off = 0;
            } else {
                memcpy(buf, D_00513DC0 + off, len);
                break;
            }
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFF) {
            return 0x81019002;
        }
        cl &= 0x7FFFFFFF;
        if (off) {
            off -= 0x400;
        }
    }
    return total;
}
