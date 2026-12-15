// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6518_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6518.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
int Libc_Strncmp__as_strncmp(char *a, char *b, int n) __asm__("strncmp");
extern int find_first_signed_byte_in_string_as_offset_or_minus_one(char *s, char c);
extern int strcmp(const char *a, const char *b);

/* Returns whether the name s fits the pattern p, where '?' is any character and '*' any run of them. */
// src: SYPHON src/lib/func_002B6518.c isWildFit
int isWildFit(char *s, char *p) {
    int q, a, n;
    while ((q = find_first_signed_byte_in_string_as_offset_or_minus_one(p, '?')), (a = find_first_signed_byte_in_string_as_offset_or_minus_one(p, '*')), q >= 0 || a >= 0) {
        if (q < 0)
            n = a;
        else if (a < 0)
            n = q;
        else
            n = q < a ? q : a;
        if (Libc_Strncmp__as_strncmp(p, s, n) != 0)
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
        while ((n = find_first_signed_byte_in_string_as_offset_or_minus_one(s, *p)) >= 0) {
            s += n;
            if (isWildFit(s++, p) == 1)
                return 1;
        }
        return 0;
    }
    return strcmp(p, s) == 0;
}
