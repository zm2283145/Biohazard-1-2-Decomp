// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > 001915C8_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/auto/main/001915C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define _calloc_r _memalign_r

typedef int s32;

void __malloc_lock(s32);
void __malloc_unlock(s32);

s32 _calloc_r(s32, s32, s32);

extern s32 _impure_ptr;

/* memalign in Outbreak: allocates aligned memory from newlib's heap, under its lock. */
// src: SOCOM2 src/auto/main/001915C8.c calloc
s32 calloc(s32 arg0, s32 arg1) __asm__("memalign");

s32 calloc(s32 arg0, s32 arg1)  {
    s32 ptr;

    __malloc_lock(_impure_ptr);
    ptr = _calloc_r(_impure_ptr, arg0, arg1);
    __malloc_unlock(_impure_ptr);
    return ptr;
}
