// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > stdio.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/stdio.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "libc/newlib_stdio.h"
#include "libc/newlib_syscalls.h"


// src: DW4 src/newlib/stdio.c __sread
int __sread(void *cookie, char *buf, int n) {
    FILE *fp = cookie;
    int ret;

    ret = _read_r(fp->_data, fp->_file, buf, n);
    if (ret >= 0) {
        fp->_offset += ret;
    } else {
        fp->_flags &= ~__SOFF;
    }
    return ret;
}


// src: DW4 src/newlib/stdio.c __swrite
int __swrite(void *cookie, const char *buf, int n) {
    FILE *fp = cookie;

    if (fp->_flags & __SAPP) {
        _lseek_r(fp->_data, fp->_file, 0, 2);
    }
    fp->_flags &= ~__SOFF;
    return _write_r(fp->_data, fp->_file, buf, n);
}

long _lseek_r(struct _reent *ptr, int fd, long offset, int whence);


// src: DW4 src/newlib/stdio.c __sseek
long __sseek(void *cookie, long offset, int whence) {
    FILE *fp = cookie;
    long ret;

    ret = _lseek_r(fp->_data, fp->_file, offset, whence);
    if (ret == -1) {
        fp->_flags &= ~__SOFF;
    } else {
        fp->_flags |= __SOFF;
        fp->_offset = ret;
    }
    return ret;
}


// src: DW4 src/newlib/stdio.c __sclose
int __sclose(void *cookie) {
    FILE *fp = cookie;

    return _close_r(fp->_data, fp->_file);
}
