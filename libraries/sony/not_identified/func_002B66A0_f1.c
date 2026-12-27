// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 1 ONLY | libraries > sony > not identified > func_002B66A0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B66A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
char * Libc_Strcpy__as_strcpy(char *d, const char *s) __asm__("strcpy");
extern char D_00267F48[];
extern char *D_00267F40;
char *strchr(const char *s, int c);

char D_00223440[16] = {
    34, 0, 0, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 0,
};

/* The library's own strtok: returns the next part of a path; a part in double quotes keeps its separators. */
// src: SYPHON src/lib/func_002B66A0.c _strtok
char *_strtok(char *str, char *delim) {
    /* match: the gotos put the scan test at the loop's bottom; while and for (;;) loops change order and registers. */
    char *tok;
    char *e;
    if (str) {
        Libc_Strcpy__as_strcpy(D_00267F48, str);
        str = D_00267F48;
        if (str) goto have;
    }
    str = D_00267F40;
    if (!str) goto ret0;
have:
    if (*str != 0) goto scan;
    return 0;
loop:
    if (str[-1] == 0) return 0;
scan:
    if (strchr(delim, *str++)) goto loop;
    tok = str - 1;
    if (*tok == '"') {
        tok = str;
        do {
        } while (!strchr(D_00223440, *str++));
    } else {
        do {
        } while (!strchr(delim, *str++));
    }
    e = str - 1;
    if (*e) D_00267F40 = str;
    else D_00267F40 = 0;
    *e = 0;
    return tok;
ret0:
    return 0;
}
