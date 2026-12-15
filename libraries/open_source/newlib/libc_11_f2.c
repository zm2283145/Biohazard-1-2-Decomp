// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > libc_11_f2.c */
/* main: Sony and C runtime library code (libc). */

/* newlib's reentrancy data, as far as strtok needs it */
struct _reent {
    char pad00[0x5C];
    char *_strtok_last; /* 0x5C */
};

extern struct _reent *_impure_ptr;
extern char *strtok_r(char *s, const char *delim, char **lasts);

/* Splits a text at any of the delimiter characters; a call with s = 0 goes on with the same text. */
// src: SYPHON src/lib/libc/libc_11.c strtok
char *strtok(char *s, const char *delim) {
    return strtok_r(s, delim, &_impure_ptr->_strtok_last);
}
