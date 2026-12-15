// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB898_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/test_libmc2_handle_zero_or_one_has_registered_device_record_candidate.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int a; int pad[6]; } EB898;
extern EB898 D_0026DDC8[];

/* Returns whether a socket entry is in use. */
// src: SYPHON src/lib/test_libmc2_handle_zero_or_one_has_registered_device_record_candidate.c test_libmc2_handle_zero_or_one_has_registered_device_record_candidate
int test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(unsigned int i) {
    if (i >= 2)
        return 0;
    return D_0026DDC8[i].a != 0;
}
