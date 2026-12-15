// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_127E38.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_127E38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00489738 _impure_ptr
#define D_0058805C errno
#define Libc_Read read
#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock
extern int D_0058805C;
extern int Libc_Read(int fd, void* buf, unsigned int cnt);
extern struct reent_00127E38 { int _errno; };

// src: SYPHON src/lib/libc/libc_127E38.c Newlib_ReadR
long Newlib_ReadR(struct reent_00127E38* ptr, int fd, void* buf, unsigned int cnt) __asm__("_read_r");
long Newlib_ReadR(struct reent_00127E38* ptr, int fd, void* buf, unsigned int cnt) {
    long ret;
    D_0058805C = 0;
    if ((ret = Libc_Read(fd, buf, cnt)) == -1 && D_0058805C != 0)
        ptr->_errno = D_0058805C;
    return ret;
}

#include "libgcc/types_7.h"
extern void* D_00489738;
extern void Newlib_MallocLock(void* r);
extern void Newlib_MallocUnlock(void* r);
extern void* _realloc_r(void* reent, unsigned int n, unsigned int elem_size);

// src: SYPHON src/lib/libc/libc_127E38.c Libc_Realloc
void* Libc_Realloc(unsigned int n, unsigned int size) __asm__("realloc");
void* Libc_Realloc(unsigned int n, unsigned int size) {
    void* r;
    Newlib_MallocLock(D_00489738);
    r = _realloc_r(D_00489738, n, size);
    Newlib_MallocUnlock(D_00489738);
    return r;
}

