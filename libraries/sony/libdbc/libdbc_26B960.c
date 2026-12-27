// cc: ee-gcc2.9-991111-01 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libdbc > libdbc_26B960.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B960.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_004FBB88 pad2_info

typedef struct { int f0; int f4; int f8; int fc; char pad[0x334 - 0x10]; } E26B960;

extern E26B960 D_004FBB88[];

typedef struct { char pad[0x7C]; int f7c; } R26B960;

extern R26B960* scePad2GetSide(int port);

char D_00223258[8] = "ERROR";

char D_00223260[16] =
    "EXECCMD\0"
    "STABLE";

#ifdef VERSION_F2
char f2_D_00229E70[16] = "NOLINK";
#else
char D_00223270[16] = "NOLINK";
#endif

extern unsigned char D_00223268[];

#ifdef VERSION_F2
void * const dat_0048B260[8] = {
    (void *const)f2_D_00229E70, (void *const)D_00223268, (void *const)D_00223260, (void *const)D_00223258,
    (void *const)0x49497350, (void *const)0x6d62696c, (void *const)0x20203263, (void *const)0x30323033,
};
#else
void * const dat_0048B260[8] = {
    (void *const)D_00223270, (void *const)D_00223268, (void *const)D_00223260, (void *const)D_00223258,
    (void *const)0x49497350, (void *const)0x6d62696c, (void *const)0x20203263, (void *const)0x31313832,
};
#endif

// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2CheckDma
int scePad2CheckDma(int port)  {
    R26B960* r = scePad2GetSide(port);
    int v = r->f7c;
    if (v == 0) return 0;
    if (v == D_004FBB88[port].f8) return 0;
    D_004FBB88[port].f8 = v;
    return 1;
}

typedef struct { int on; int w; int a; int b; } DbcBit;

// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2SetButtonOrder
int scePad2SetButtonOrder(unsigned char *bits, DbcBit *o)  {
    int i, bit = 0, a = 0, b = 0;
    for (i = 0; i < 40; i++, o++) {
        if ((*bits >> bit) & 1) {
            o->on = 1;
            o->a = a;
            o->b = b;
            if ((unsigned int)(i - 16) < 16 || (unsigned int)(i - 35) < 4) {
                o->w = 8;
                a++;
            } else {
                b++;
                o->w = 1;
                if ((b & 7) == 0) {
                    a++;
                    b = 0;
                }
            }
        } else {
            o->on = 0;
            o->a = 0;
            o->b = 0;
        }
        bit++;
        if ((bit & 7) == 0) {
            bits++;
            bit = 0;
        }
    }
    return 1;
}

void Libc_Strcpy__as_strcpy(char* d, char* s) __asm__("strcpy");

extern void * const dat_0048B260[];

extern char D_00223278[];

extern void Libc_Strcpy__as_strcpy(char* d, char* s);

// src: SYPHON src/lib/libdbc/libdbc_26B960.c scePad2StateIntToStr
void scePad2StateIntToStr(unsigned int i, char* dst)  {
    if (i < 4) {
        Libc_Strcpy__as_strcpy(dst, ((char**)dat_0048B260)[i]);
        return;
    }
    dst[0] = D_00223278[0];
}

typedef struct {
    unsigned long cmd : 14;
    unsigned long mode : 2;
    unsigned long len : 8;
    unsigned long dev : 8;
} DbcCmd_baa8;

extern int sceDbcReceiveData(int port, DbcCmd_baa8 cmd, int *len, unsigned char *out);

// src: SYPHON src/lib/libdbc/libdbc_26B960.c sceVibGetProfile
int sceVibGetProfile(int port, unsigned char *out)  {
    int buf;
    int r;
    DbcCmd_baa8 c;

    c.cmd = 2;
    c.mode = 2;
    c.len = 3;
    c.dev = 1;
    r = sceDbcReceiveData(port, c, &buf, out);
    if (r < 0) return r;
    return buf;
}
