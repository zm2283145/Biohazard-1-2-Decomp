// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6518_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6518.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define func_002B6318 func_001821A8
#define isWildFit func_00182388
extern int func_002B6318(char *s, char c);
extern int Libc_Strncmp(char *a, char *b, int n) __asm__("strncmp");
extern int strcmp(const char *a, const char *b);

/* Returns whether the name s fits the pattern p, where '?' is any character and '*' any run of them. */
// src: SYPHON src/lib/func_002B6518.c isWildFit
int isWildFit(char *s, char *p) {
    int q, a, n;
    while ((q = func_002B6318(p, '?')), (a = func_002B6318(p, '*')), q >= 0 || a >= 0) {
        if (q < 0)
            n = a;
        else if (a < 0)
            n = q;
        else
            n = q < a ? q : a;
        if (Libc_Strncmp(p, s, n) != 0)
            return 0;
        p += n;
        s += n;
        while (*p == '?') {
            if (*s == 0)
                return 1;
            s++;
            p++;
        }
        if (*p != '*')
            continue;
        do
            p++;
        while (*p == '*' || *p == '?');
        if (*p == 0)
            return 1;
        while ((n = func_002B6318(s, *p)) >= 0) {
            s += n;
            if (isWildFit(s, p) == 1)
                return 1;
            s++;
        }
        return 0;
    }
    return strcmp(p, s) == 0;
}
