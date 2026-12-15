// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BC788_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/test_libmc2_handle_dbc_dma_socket_ready_class.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int v; int pad[6]; } EC788;
extern EC788 D_0026DDCC[];
extern int sceDbcGetConnection(int h);

/* Returns whether a card's socket still has its connection. */
// src: SYPHON src/lib/test_libmc2_handle_dbc_dma_socket_ready_class.c test_libmc2_handle_dbc_dma_socket_ready_class
int test_libmc2_handle_dbc_dma_socket_ready_class(int i) {
    return sceDbcGetConnection(D_0026DDCC[i].v) != 3;
}
