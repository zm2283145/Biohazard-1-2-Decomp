// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB970_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/store_four_word_libmc2_device_geometry_descriptor.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { unsigned char b[16]; } K2BB970;
typedef struct { K2BB970 k; unsigned char pad[12]; } E2BB970;
extern E2BB970 D_0026DDD0[];

/* Stores a card's geometry (four words) in its socket entry. */
// src: SYPHON src/lib/store_four_word_libmc2_device_geometry_descriptor.c store_four_word_libmc2_device_geometry_descriptor
int store_four_word_libmc2_device_geometry_descriptor(int i, K2BB970* k) {
    D_0026DDD0[i].k = *k;
    return 1;
}
