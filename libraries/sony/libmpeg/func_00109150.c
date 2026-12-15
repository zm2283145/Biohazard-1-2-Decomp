// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_00109150.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_00109150.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define __muldi3 __muldi3
#define F(p, o, T) (*(T *)((char *)(p) + (o)))
extern long __muldi3(long, long);

// src: SYPHON src/lib/libmpeg/func_00109150.c _getPtsDtsFlags
void _getPtsDtsFlags(void *m, void *pic, long *pts, long *dts, long *flags) __asm__("_pictureTimeStamp");
void _getPtsDtsFlags(void *m, void *pic, long *pts, long *dts, long *flags) {
    int base, n, f, odd;

    if (F(m, 0x8C, int)) {
        if (F(pic, 0x18, long) < 0 && (base = F(m, 0x98, int)) >= 0) {
            n = F(m, 0xA0, long);
            f = F(m, 0xA8, int);
            odd = (n & 1) & ((f & 1) & (F(m, 0x90, long) & 1));
            *pts = base + ((int)(__muldi3(F(m, 0x90, long), n) >> 1) + odd);
            if ((n & 1) & F(m, 0x90, long))
                F(m, 0xA8, int) = f + 1;
        } else {
            *pts = F(pic, 0x18, long);
        }
    } else {
        *pts = F(pic, 0x18, long);
    }
    if (F(m, 0x110, int) == 2 && F(m, 0x108, long) >= 0) {
        *pts = F(m, 0x108, long);
        F(m, 0x110, int) = 0;
        F(m, 0x108, long) = -1;
    }
    *dts = F(pic, 0x20, long);
    *flags = (((long)F(pic, 0x34, int) << 8 | (long)F(pic, 0x40, int) << 5)
              | ((long)F(pic, 0x30, int) << 3 | (long)F(pic, 0x38, int) << 7))
             | ((long)F(pic, 0x2C, int) | (long)F(pic, 0x3C, int) << 6);
}

