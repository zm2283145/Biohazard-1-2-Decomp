// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_124C58.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_124C58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern struct siov_00124C58 { const void* iov_base; unsigned int iov_len; };
extern struct suio_00124C58 { struct siov_00124C58* uio_iov; int uio_iovcnt; int uio_resid; };
extern int __sfvwrite(void* fp, struct suio_00124C58* uio);

// src: SYPHON src/lib/libc/libc_124C58.c Libc_Fwrite
unsigned int Libc_Fwrite(const void* buf, unsigned int size, unsigned int count, void* fp) {
  unsigned int n;
  struct suio_00124C58 uio;
  struct siov_00124C58 iov;

  iov.iov_base = buf;
  uio.uio_resid = iov.iov_len = n = count * size;
  uio.uio_iov = &iov;
  uio.uio_iovcnt = 1;

  if (__sfvwrite(fp, &uio) == 0)
    return count;
  return (n - uio.uio_resid) / size;
}
