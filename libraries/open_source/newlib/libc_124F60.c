// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_124F60.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_124F60.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_0058805C errno
#define Libc_Isatty isatty
#define Libc_Lseek lseek
#define Newlib_CleanupR _cleanup_r
#define Newlib_Sseek __sseek

extern int D_0058805C;

extern int Libc_Lseek(int fd, void* buf, unsigned int cnt);

extern struct reent_00124F80 { int _errno; };

// src: SYPHON src/lib/libc/libc_124F60.c Newlib_LseekR
int Newlib_LseekR(struct reent_00124F80* ptr, int fd, void* buf, unsigned int cnt) __asm__("_lseek_r");

int Newlib_LseekR(struct reent_00124F80* ptr, int fd, void* buf, unsigned int cnt)  {
    int ret;
    D_0058805C = 0;
    if ((ret = Libc_Lseek(fd, buf, cnt)) == -1 && D_0058805C != 0)
        ptr->_errno = D_0058805C;
    return ret;
}

typedef struct reent_X { char pad[0x3C]; void (*__cleanup)(void); } reent_X;

typedef struct { unsigned char* _p; int _r; int _w; short _flags; short _file; unsigned char* _bf_base; int _bf_size; int _lbfsize; void* _cookie; void* _read; void* _write; void* _seek; void* _close; unsigned char* _ub_base; int _ub_size; unsigned char* _up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1]; unsigned char* _lb_base; int _lb_size; int _blksize; int _offset; reent_X* _data; } FILE_X;

extern struct stat_X { short st_dev; unsigned short st_ino; unsigned int st_mode; char rest[0x68]; };

extern int Newlib_FstatR(reent_X* r, int fd, struct stat_X* st);

extern void* _malloc_r(reent_X* r, unsigned int n);

extern int Libc_Isatty(int fd);

extern long Newlib_Sseek();

extern void Newlib_CleanupR(void);

// src: SYPHON src/lib/libc/libc_124F60.c Newlib_Smakebuf
void Newlib_Smakebuf(register FILE_X *fp) __asm__("__smakebuf");

void Newlib_Smakebuf(register FILE_X *fp)  {
  register unsigned int size, couldbetty;
  register void *p;
  struct stat_X st;

  if (fp->_flags & 0x0002)
    {
      fp->_bf_base = fp->_p = fp->_nbuf;
      fp->_bf_size = 1;
      return;
    }
  if (fp->_file < 0 || Newlib_FstatR (fp->_data, fp->_file, &st) < 0)
    {
      couldbetty = 0;
      size = 1024;
      fp->_flags |= 0x0800;
    }
  else
    {
      couldbetty = (st.st_mode & 0170000) == 0020000;
      size = 1024;
      if ((st.st_mode & 0170000) == 0100000 && fp->_seek == Newlib_Sseek)
	{
	  fp->_flags |= 0x0400;
	  fp->_blksize = size;
	}
      else
	fp->_flags |= 0x0800;
    }
  if ((p = _malloc_r (fp->_data, size)) == 0)
    {
      fp->_flags |= 0x0002;
      fp->_bf_base = fp->_p = fp->_nbuf;
      fp->_bf_size = 1;
    }
  else
    {
      fp->_data->__cleanup = Newlib_CleanupR;
      fp->_flags |= 0x0080;
      fp->_bf_base = fp->_p = (unsigned char *) p;
      fp->_bf_size = size;
      if (couldbetty && Libc_Isatty (fp->_file))
	fp->_flags |= 0x0001;
    }
}

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef D_00489738 /* merge_units */
