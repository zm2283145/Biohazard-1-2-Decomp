// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B5A0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B5A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_004FBB88 pad2_info

typedef struct {
    int h0;
    int active;
    char rest[0x334 - 8];
} Dev_b5a0;

typedef struct {
    unsigned char b0;
    int active;
} Ent_b5a0;

extern Dev_b5a0 D_004FBB88[];

extern int scePad2LinkDriver(int dev);

extern int scePad2CheckDma(int dev);

extern Ent_b5a0 *scePad2GetSide2(int dev);

extern void scePad2InitDmaDBuff(int dev);

extern int sceDbcReceiveData(int a, int b, int *len, unsigned char *out);

// src: SYPHON src/lib/libdbc/libdbc_26B5A0.c scePad2GetState
int scePad2GetState(int dev)  {
    unsigned char data;
    int len;
    long c;
    Ent_b5a0 *p;

    if (D_004FBB88[dev].active == 0) {
        if (scePad2LinkDriver(dev) < 0) return 0;
    }
    if (scePad2CheckDma(dev) != 0) {
        p = scePad2GetSide2(dev);
        if (p->active == 0) {
            if (scePad2LinkDriver(dev) < 0) goto fail;
        }
        data = p->b0;
    } else {
        c &= ~0x3FFFL;
        c |= 12;
        c &= ~0xC000L;
        c |= 0x8000;
        c &= ~0xFF0000L;
        c |= 0x10000;
        c &= ~0xFF000000L;
        c |= 0x1000000;
        if (sceDbcReceiveData(dev, c, &len, &data) < 0) {
        fail:
            D_004FBB88[dev].active = 0;
            scePad2InitDmaDBuff(dev);
            return 0;
        }
    }
    return data;
}
