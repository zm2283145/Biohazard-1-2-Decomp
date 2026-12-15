// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > vfprintf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/vfprintf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_locale.h"
#include "libc/newlib_mprec.h"
#include "libc/math_2.h"

int exponent(char *, int, int);

// src: DW4 src/newlib/vfprintf.c __sprint
int __sprint(FILE *fp, register struct __suio *uio)  {
        register int err;
        if (uio->uio_resid == 0) {
                uio->uio_iovcnt = 0;
                return (0);
        }
        err = __sfvwrite(fp, uio);
        uio->uio_resid = 0;
        uio->uio_iovcnt = 0;
        return (err);
}

// src: DW4 src/newlib/vfprintf.c __sbprintf
int __sbprintf(register FILE *fp, const char *fmt, va_list ap)  {
        int ret;
        FILE fake;
        unsigned char buf[1024];
        fake._data = fp->_data;
        fake._flags = fp->_flags & ~__SNBF;
        fake._file = fp->_file;
        fake._cookie = fp->_cookie;
        fake._write = fp->_write;
        fake._bf._base = fake._p = buf;
        fake._bf._size = fake._w = sizeof(buf);
        fake._lbfsize = 0;
        ret = vfprintf(&fake, fmt, ap);
        if (ret >= 0 && fflush(&fake))
                ret = (-1);
        if (fake._flags & __SERR)
                fp->_flags |= __SERR;
        return (ret);
}

// src: DW4 src/newlib/vfprintf.c vfprintf
int
vfprintf(FILE * fp ,
        const char *fmt0 ,
        va_list ap)  {
  CHECK_INIT (fp);
  return _vfprintf_r (fp->_data, fp, fmt0, ap);
}

int
_vfprintf_r(struct _reent *data ,
        FILE * fp ,
        const char *fmt0 ,
        va_list ap);

// src: DW4 src/newlib/vfprintf.c exponent
int exponent(char *p0, int exp, int fmtch)  {
        register char *p, *t;
        char expbuf[308];
        p = p0;
        *p++ = fmtch;
        if (exp < 0) {
                exp = -exp;
                *p++ = '-';
        }
        else
                *p++ = '+';
        t = expbuf + 308;
        if (exp > 9) {
                do {
                        *--t = ((exp % 10) + '0');
                } while ((exp /= 10) > 9);
                *--t = ((exp) + '0');
                for (; t < expbuf + 308; *p++ = *t++);
        }
        else {
                *p++ = '0';
                *p++ = ((exp) + '0');
        }
        return (p - p0);
}
