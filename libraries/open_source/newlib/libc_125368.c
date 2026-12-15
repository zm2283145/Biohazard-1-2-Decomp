// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_125368.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125368.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_00489738 _impure_ptr
#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock

extern int D_00489738;

extern void Newlib_MallocLock(int);

extern int _malloc_r(int, int);

extern void Newlib_MallocUnlock(int);

// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
int Libc_Malloc(int a) __asm__("malloc");

int Libc_Malloc(int a)  {
    int r;
    Newlib_MallocLock(D_00489738);
    r = _malloc_r(D_00489738, a);
    Newlib_MallocUnlock(D_00489738);
    return r;
}

extern void _free_r(int, int);

// src: SYPHON src/lib/libc/libc_125368.c Libc_Free
void Libc_Free(int a) __asm__("free");

void Libc_Free(int a)  {
    Newlib_MallocLock(D_00489738);
    _free_r(D_00489738, a);
    Newlib_MallocUnlock(D_00489738);
}

#if 0 /* merge_units */

extern void Newlib_MallocLock(void *);

#endif /* merge_units */
#define Newlib_MallocLock(a0) (Newlib_MallocLock((int)(a0))) /* merge_units */
#if 0 /* merge_units */

extern void Newlib_MallocUnlock(void *);

#endif /* merge_units */
#define Newlib_MallocUnlock(a0) (Newlib_MallocUnlock((int)(a0))) /* merge_units */
#if 0 /* merge_units */

extern void _free_r(void *, void *);

#endif /* merge_units */
#define _free_r(a0, a1) (_free_r((int)(a0), (int)(a1))) /* merge_units */
#undef Newlib_MallocLock /* merge_units */
#undef Newlib_MallocUnlock /* merge_units */
#undef _free_r /* merge_units */
