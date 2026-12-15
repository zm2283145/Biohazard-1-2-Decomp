// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > loadfile > func_0010EDE8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/loadfile/func_0010EDE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0010EDD8 _SetTLBEntry
#define func_0010EDE8 SetTLBEntry

extern int func_0010EDD8(int);


// src: PES6 src/sdk/loadfile/func_0010EDE8.c func_0010EDE8
int func_0010EDE8(int x) {
    if ((unsigned int)(x - 0xD) >= 0x23)
        return -1;
    return func_0010EDD8(x);
}
