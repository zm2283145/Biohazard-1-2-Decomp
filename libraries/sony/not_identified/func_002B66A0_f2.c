// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > sony > not identified > func_002B66A0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B66A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_004AC1C0 f2_D_00229F70
#define D_00512B80 D_002771C0
#define D_00512B88 D_002771C8
#define _strtok func_00182508
extern char D_00512B88[];
extern char *D_00512B80;
extern char D_004AC1C0[];
char *Libc_Strcpy(char *d, const char *s) __asm__("strcpy");
char *strchr(const char *s, int c);

char f2_D_00229F70[] = "\"";

/* The library's own strtok: returns the next part of a path; a part in double quotes keeps its separators. */
// src: SYPHON src/lib/func_002B66A0.c _strtok
char *_strtok(char *str, char *delim) {
    char *tok;
    if (str) {
        Libc_Strcpy(D_00512B88, str);
        str = D_00512B88;
    }
    if (!str) {
        str = D_00512B80;
        if (!str) {
            return 0;
        }
    }
    if (*str == 0) {
        return 0;
    }
    while (strchr(delim, *str++)) {
        if (str[-1] == 0) {
            return 0;
        }
    }
    tok = str - 1;
    if (*tok == '"') {
        tok = str;
        do {
        } while (!strchr(D_004AC1C0, *str++));
    } else {
        do {
        } while (!strchr(delim, *str++));
    }
    if (*(str - 1)) {
        D_00512B80 = str;
    }
    else D_00512B80 = 0;
    *(str - 1) = 0;
    return tok;
}
