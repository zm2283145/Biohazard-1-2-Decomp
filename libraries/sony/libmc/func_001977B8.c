// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_001977B8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_001977B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00197530 convertfrombcd
#define func_00197598 converttobcd
#define func_00197760 addhour
#define func_00197790 subhour
#define func_001977B8 AdjustTime

extern struct Time { unsigned char h, d, min; };
void func_00197530(struct Time *);
void func_00197760(struct Time *);
void func_00197790(struct Time *);
void func_00197598(struct Time *);


// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_001977B8.c func_001977B8
void func_001977B8(struct Time *t, int d) {
    int m;
    func_00197530(t);
    m = t->min + d;
    if (m >= 0) {
        while (m >= 60) {
            func_00197760(t);
            m -= 60;
        }
    } else {
        while (m < 0) {
            m += 60;
            func_00197790(t);
        }
    }
    t->min = m;
    func_00197598(t);
}
