// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_fclose_0011B380.c */
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/newlib_fclose_0011B380.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0043B6F8 _impure_ptr
#define func_0011B380 fclose
#define func_0011B480 fflush
#define func_0011B7A8 __sinit
#define func_0011BAE0 _free_r

#include "other/newlib_stdio_types.h"
extern Reent *D_0043B6F8;
extern void func_0011B7A8(Reent *);
extern int func_0011B480(FILE *);
extern void func_0011BAE0(void *, void *);
#define __SWR 0x0008
#define __SMBF 0x0080
#define EOF (-1)
#define CHECK_INIT(fp) do { \
    if ((fp)->_data == 0) (fp)->_data = D_0043B6F8; \
    if (!(fp)->_data->__sdidinit) func_0011B7A8((fp)->_data); \
} while (0)
#define HASUB(fp) ((fp)->_ub._base != 0)
#define FREEUB(fp) do { \
    if ((fp)->_ub._base != (fp)->_ubuf) \
        func_0011BAE0((fp)->_data, (char *)(fp)->_ub._base); \
    (fp)->_ub._base = 0; \
} while (0)
#define HASLB(fp) ((fp)->_lb._base != 0)
#define FREELB(fp) do { \
    func_0011BAE0((fp)->_data, (char *)(fp)->_lb._base); \
    (fp)->_lb._base = 0; \
} while (0)

// src: MVC2 src/newlib_fclose_0011B380.c func_0011B380
int func_0011B380(register FILE *fp) {
    int r;
    if (fp == 0) return 0;
    CHECK_INIT(fp);
    if (fp->_flags == 0) return 0;
    r = fp->_flags & __SWR ? func_0011B480(fp) : 0;
    if (fp->_close != 0 && (*fp->_close)(fp->_cookie) < 0)
        r = EOF;
    if (fp->_flags & __SMBF)
        func_0011BAE0(fp->_data, (char *)fp->_bf._base);
    if (HASUB(fp)) FREEUB(fp);
    if (HASLB(fp)) FREELB(fp);
    fp->_flags = 0;
    return r;
}
