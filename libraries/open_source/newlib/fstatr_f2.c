// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > fstatr_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/fstatr.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data. */

#include "libc/newlib.h"
#undef errno

extern int errno;

extern int fstat(int fd, struct stat *pstat);

/* Reads a file's state for newlib and stores the error code, if any, in its reentrancy data. */
// src: SOCOM2 src/lib/libc/fstatr.c _fstat_r
int _fstat_r(struct _reent *ptr, int fd, struct stat *pstat) __asm__("Newlib_FstatR");

int _fstat_r(struct _reent *ptr, int fd, struct stat *pstat)  {
	int ret;

	errno = 0;
	if ((ret = fstat(fd, pstat)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
