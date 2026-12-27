// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libmc2 > func_002B4E50.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B4E50.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int x0; int x4; int x8; } T2B4E50;
extern int D_00211F90;
extern int D_0025BA04;
extern T2B4E50 D_0025BF20;
extern int DeleteSema(int);
extern int TerminateThread(int);
extern int DeleteThread(int);
extern int scePrintf(const char *, ...);
extern void _sceMcCoreEnd(void);

extern char D_00223280[];

#ifndef VERSION_F2
char D_00223280[32] = "libmc2: TerminateTread faild\n";
#endif

// src: SYPHON src/lib/func_002B4E50.c sceMc2End
int sceMc2End(void) {
    if (D_00211F90 == 0) return 0x81018001;
    if (D_0025BA04) return 0x81010010;
    if (D_0025BF20.x4 >= 0) DeleteSema(D_0025BF20.x4);
    if (D_0025BF20.x8 >= 0) DeleteSema(D_0025BF20.x8);
    if (D_0025BF20.x0 >= 0) {
        if (TerminateThread(D_0025BF20.x0) < 0) scePrintf(D_00223280 /* "libmc2: TerminateTread faild\n" */);
        DeleteThread(D_0025BF20.x0);
    }
    _sceMcCoreEnd();
    D_00211F90 = 0;
    return 0;
}
