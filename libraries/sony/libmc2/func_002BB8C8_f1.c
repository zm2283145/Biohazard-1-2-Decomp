// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB8C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB8C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int used; int sock; int pad[5]; } Sock;
extern Sock D_0026DDC8[];
extern int test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(int);
extern int sceDbcDeleteSocket(int);

/* Closes a socket and frees its entry; returns 0 when the entry is not in use. */
// src: SYPHON src/lib/func_002BB8C8.c _sceMcCoreDeleteSocket
int _sceMcCoreDeleteSocket(int i) {
    if (test_libmc2_handle_zero_or_one_has_registered_device_record_candidate(i) == 0) return 0;
    sceDbcDeleteSocket(D_0026DDC8[i].sock);
    D_0026DDC8[i].used = 0;
    return 1;
}
