// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326190.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with
   the author's permission): src/lib/lgaud/lgaud_326190.c. */

typedef struct {
    unsigned char b[8];
} ScfBytes8;

extern ScfBytes8 gConfig;

// src: SYPHON src/lib/lgaud/lgaud_326190.c sceScfSetT10kConfig
void sceScfSetT10kConfig(ScfBytes8 *p) {
    gConfig = *p;
}
