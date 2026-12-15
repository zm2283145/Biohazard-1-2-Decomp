// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > initialize_mc2_socket.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC828.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int f0; int f4; int pad[7]; int f24; } SC828;
extern SC828 D_006B9640;
extern void* memset(void* s, int c, unsigned int n);

// src: SYPHON src/lib/func_002BC828.c initialize_mc2_socket
void initialize_mc2_socket(void) {
    SC828* s = &D_006B9640;
    memset(s, 0, 0x28);
    s->f24 = 0;
    s->f4 = -1;
}
