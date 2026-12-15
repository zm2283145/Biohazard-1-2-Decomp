// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002B6448_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6448.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define func_002B6448 func_001822D0
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);

extern char D_00229F60[];
extern char D_00229F68[];

/* Returns whether the last part of a path is shorter than 32 characters and is neither "." nor "..". */
// src: SYPHON src/lib/func_002B6448.c func_002B6448
int func_002B6448(char *path) {
    char buf[0x20];
    if (strchr(path, '/')) {
        if (strlen(strrchr(path, '/') + 1) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, strrchr(path, '/') + 1);
    } else {
        if (strlen(path) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, path);
    }
    if (strcmp(buf, D_00229F60 /* "." */) == 0 || strcmp(buf, D_00229F68 /* ".." */) == 0) return 0;
    return 1;
}
