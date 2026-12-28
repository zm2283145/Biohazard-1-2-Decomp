// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6448_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/test_libmc2_short_basename_excluding_dot_and_dotdot.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);

extern char D_00223438[];

char D_00223430[16] = {
    46, 0, 0, 0, 0, 0, 0, 0, 46, 46, 0, 0, 0, 0, 0, 0,
};

/* Returns whether the last part of a path is shorter than 32 characters and is neither "." nor "..". */
// src: SYPHON src/lib/test_libmc2_short_basename_excluding_dot_and_dotdot.c test_libmc2_short_basename_excluding_dot_and_dotdot
int test_libmc2_short_basename_excluding_dot_and_dotdot(char *path) {
    char buf[0x20];
    if (strchr(path, '/')) {
        if (strlen(strrchr(path, '/') + 1) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, strrchr(path, '/') + 1);
    } else {
        if (strlen(path) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, path);
    }
    if (strcmp(buf, D_00223430 /* "." */) == 0 || strcmp(buf, D_00223438 /* ".." */) == 0) return 0;
    return 1;
}
