// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B67C0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B67C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define _get_dir_nest func_00182628

/* Counts the '/' in a path. */
// src: SYPHON src/lib/func_002B67C0.c _get_dir_nest
int _get_dir_nest(char *s) {
    int n = 0;
    while (*s) {
        if (*s == '/') n++;
        s++;
    }
    return n;
}
