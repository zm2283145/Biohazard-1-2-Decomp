// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B69A0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B69A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_004AC1C8 D_00229F78
#define D_00512C88 D_002772C8
#define _sceMcFatInit func_001827F8
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache69A0;
extern MC2Cache69A0 D_00512C88[];
extern void* memcpy(void*, const void*, unsigned int);
extern char D_004AC1C8[2];

/* Resets both cards' state: no cached FAT clusters, card check due, "/" as the current directory. */
// src: SYPHON src/lib/func_002B69A0.c _sceMcFatInit
int _sceMcFatInit(void) {
    int i;
    for (i = 0; i < 2; i++) {
        D_00512C88[i].f800 = -1;
        D_00512C88[i].f804 = -1;
        D_00512C88[i].f894 = 0;
        D_00512C88[i].f888 = 1;
        D_00512C88[i].f88C = 0;
        D_00512C88[i].f890 = 0;
        /* Reuse the shared root-directory string, including its terminator. */
        memcpy(D_00512C88[i].cwd, D_004AC1C8, 2);
    }
    return 1;
}
