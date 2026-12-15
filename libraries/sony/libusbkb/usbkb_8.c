// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_004A5A50 Keypad_table
#define D_004F5780 USBKB

typedef struct { unsigned char key; char pad; unsigned short val; } K223F10;

extern K223F10 D_004A5A50[2][21];

// src: SYPHON src/lib/usbkb/usbkb_8.c cnv_keypad
unsigned int cnv_keypad(int set, unsigned char k)  {
    unsigned int c = k;
    unsigned int i;
    int t = set & 1;
    for (i = 0; i < 21; i++) {
        if (k == D_004A5A50[t][i].key) {
            c = D_004A5A50[t][i].val | 0x4000;
            break;
        }
    }
    return c;
}

typedef struct { int f0; int f4; int f8; int mode; int f10; int f14; int f18; int f1c; unsigned short s20; unsigned short buf[4]; char pad2[2]; int wr; int rd; int count; } E223F80;

typedef struct { int count; E223F80* tbl; int f8; int fc; int f10; } G223F80;

extern G223F80 D_004F5780;

// src: SYPHON src/lib/usbkb/usbkb_8.c sceUsbKbSetReadMode
int sceUsbKbSetReadMode(int i, unsigned int mode)  {
    E223F80* e; int off;
    if (i >= D_004F5780.count) return -11;
    if (mode >= 2) return -12;
    off = i * sizeof(E223F80);
    e = (E223F80*)(off + (int)D_004F5780.tbl);
    if (mode != e->mode) {
        e->f14 = 0;
        e->wr = 0;
        e->rd = 0;
        D_004F5780.f10 = 0;
        e->s20 = 0;
    }
    e->mode = mode;
    return 0;
}

typedef struct { int f0; int f4; int f8; int mode; int f10; int f14; int f18; int f1c; unsigned short s20; unsigned short buf[4]; char pad2[2]; int wr; int rd; int count; } E223FF0;

typedef struct { unsigned int count; E223FF0* tbl; } G223FF0;

#if 0 /* merge_units */

extern G223FF0 D_004F5780;

#endif /* merge_units */
#define D_004F5780 (*(G223FF0*)&D_004F5780) /* merge_units */
#undef D_004F5780 /* merge_units */
