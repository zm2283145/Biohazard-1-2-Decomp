// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0910.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_set_mem_functions: replaces the allocator used by RCOM; ignored unless all three functions are given.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0910.c. */

extern char *(*D_00718684)();

extern void (*D_00718688)();

extern char *(*D_0071868C)();

extern char *(*D_00718690)();

extern void (*D_00718694)();

void * malloc();

char *(*D_00718684)() = malloc;

// src: PES6 src/overlays/https/func_00BC0910.c func_00BC0910
void R_set_mem_functions(char *(*m)(), char *(*r)(), void (*f)()) {
    if (((m == 0) || (r == 0)) || (f == 0)) {
        return;
    }
    D_0071868C = m;
    D_00718690 = r;
    D_00718694 = f;
    D_00718684 = m;
    D_00718688 = f;
}
