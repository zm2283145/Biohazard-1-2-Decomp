// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_00223B90.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/func_00223B90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { char pad[0x10]; unsigned short s10; unsigned short buf[4]; char pad2[2]; int wr; int rd; int count; } Q223B90;
typedef struct { int f0; int f4; int f8; int fc; Q223B90 q; } E223B90;
extern E223B90* D_00322784;

// src: SYPHON src/lib/usbkb/func_00223B90.c push_repbuf
int push_repbuf(int i, unsigned short v) {
    Q223B90* q = &D_00322784[i].q;
    if (q->count >= 4) return -1;
    q->buf[q->wr++] = v;
    if (q->wr >= 4) q->wr = 0;
    q->count++;
    return 0;
}
