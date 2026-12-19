/* FILE 2 ONLY | online > game session > stubs_f2.c */
/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"

void func_007D5210(void *, char *, char *, char *);

/* Passes its four arguments on to func_007D5210.
   File 2 only. */
void func_00823050(void *r, char *a, char *b, char *c) {
    func_007D5210(r, a, b, c);
}

/* Returns 0.
   File 2 only. */
s32 func_007D6D50(void) {
    return 0;
}
