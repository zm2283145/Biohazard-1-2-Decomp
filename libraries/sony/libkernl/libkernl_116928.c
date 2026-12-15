// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_116928.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_116928.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { int a; int b; } Pair6928;

extern const unsigned int dat_004870A0[464];

extern const unsigned int dat_004877E0[10];

extern void * const dat_00487808[16];

extern void setup_void_5(int, int);

extern int GetEntryAddress_void_3(int);

extern void Copy_void_5(unsigned int, void *, int);

extern void FlushCache(int);

// src: SYPHON src/lib/libkernl/libkernl_116928.c InitAlarm
void InitAlarm(void)  {
    Pair6928 *p;
    unsigned int i;
    if (!(*(volatile unsigned int *)0x10001810 & 0x100)) {
        setup_void_5(((Pair6928*)dat_00487808)[0].a, ((Pair6928*)dat_00487808)[0].b);
        Copy_void_5(0x80076000, ((char*)dat_004870A0), 0x740);
        Copy_void_5(0x82000, ((char*)dat_004877E0), 0x28);
        FlushCache(0);
        FlushCache(2);
        setup_void_5(((Pair6928*)dat_00487808)[1].a, ((Pair6928*)dat_00487808)[1].b);
        p = &((Pair6928*)dat_00487808)[2];
        for (i = 2; i < 8; i++, p++) {
            setup_void_5(p->a, GetEntryAddress_void_3(p->a));
        }
    }
}
