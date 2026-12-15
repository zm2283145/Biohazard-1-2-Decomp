// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > closer_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/closer.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define close func_001149C8
#include "libc/newlib.h"
#undef errno

extern int errno;

extern int close(int fd);

/* Closes a file for newlib and stores the error code, if any, in its reentrancy data. */
// src: SOCOM2 src/lib/libc/closer.c _close_r
int _close_r(struct _reent *ptr, int fd)  {
	int ret;

	errno = 0;
	if ((ret = close(fd)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
