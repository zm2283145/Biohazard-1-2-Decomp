// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > libc_125368_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125368.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define D_00489738 _impure_ptr
#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock

extern int D_00489738;
extern void Newlib_MallocLock(int);
extern void Newlib_MallocUnlock(int);
extern int _malloc_r(int, int);
extern void _free_r(int, int);

/* malloc in Outbreak: allocates memory from newlib's heap, under its lock. */
// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
int Libc_Malloc(int a) __asm__("malloc");

int Libc_Malloc(int a)  {
    int r;
    Newlib_MallocLock(D_00489738);
    r = _malloc_r(D_00489738, a);
    Newlib_MallocUnlock(D_00489738);
    return r;
}

/* free in Outbreak: gives memory back to newlib's heap, under its lock. */
// src: SYPHON src/lib/libc/libc_125368.c Libc_Free
void Libc_Free(int a) __asm__("free");

void Libc_Free(int a)  {
    Newlib_MallocLock(D_00489738);
    _free_r(D_00489738, a);
    Newlib_MallocUnlock(D_00489738);
}
