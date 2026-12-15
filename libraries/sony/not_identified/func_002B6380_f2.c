// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6380_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6380.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define isCorrNameSize func_00182208
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);

/* Returns whether the last part of a path is shorter than 32 characters. */
// src: SYPHON src/lib/func_002B6380.c isCorrNameSize
int isCorrNameSize(char *s) {
    if (strchr(s, '/')) {
        if (strlen(strrchr(s, '/') + 1) >= 0x20) return 0;
    } else if (strlen(s) >= 0x20) return 0;
    return 1;
}
