// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6318_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/find_first_signed_byte_in_string_as_offset_or_minus_one.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

/* Returns the position of a character in a text, or -1. */
// src: SYPHON src/lib/find_first_signed_byte_in_string_as_offset_or_minus_one.c find_first_signed_byte_in_string_as_offset_or_minus_one
int find_first_signed_byte_in_string_as_offset_or_minus_one(char* s, char c) {
    char* p = s;
    while (*p != 0 && *p != c) p++;
    if (*p == c) return p - s;
    return -1;
}
