// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > loadfile > func_0010EE78.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/loadfile/func_0010EE78.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001057C0 GetMemorySize
#define func_001057D0 _InitTLB
#define func_0010EE78 InitTLB
#define func_0010EEB8 InitTLB32MB

extern int func_001057C0(void);
extern int func_001057D0(void);
extern long long func_0010EEB8(void);

// src: PES6 src/sdk/loadfile/func_0010EE78.c func_0010EE78
long long func_0010EE78(void) {
    if (func_001057C0() == 0x02000000) {
        return func_0010EEB8();
    } else {
        return func_001057D0();
    }
}
