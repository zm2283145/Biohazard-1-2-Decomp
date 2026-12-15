// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_123330.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_123330.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_00489738 _impure_ptr

typedef struct A00123330 { struct A00123330 *_next; int _ind; void (*_fns[32])(void); } A00123330;

typedef struct { char p[0x3C]; void (*__cleanup)(void *); char q[0x108]; A00123330 *_atexit; } R00123330;

extern R00123330 *D_00489738;

extern void Newlib_SysExit_Thunk(int);

// src: SYPHON src/lib/libc/libc_123330.c Libc_Exit
void Libc_Exit(int code)  {
    A00123330 *p;
    int n;
    for (p = D_00489738->_atexit; p; p = p->_next)
        for (n = p->_ind; --n >= 0;)
            (*p->_fns[n])();
    if (D_00489738->__cleanup) (*D_00489738->__cleanup)(D_00489738);
    Newlib_SysExit_Thunk(code);
}

typedef struct reent_X { char pad[0x38]; int __sdidinit; void (*__cleanup)(void); } reent_X;

#if 0 /* merge_units */

extern reent_X* D_00489738;

#endif /* merge_units */
#define D_00489738 (*(reent_X **)&D_00489738) /* merge_units */
#undef D_00489738 /* merge_units */
