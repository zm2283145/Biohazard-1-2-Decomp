/* FILE 1 ONLY | engine > not sorted yet > stubs_f1.c */
/* File 1's own small functions (no File 2 twin): ones returning a constant. */
#include "common.h"

/* Returns 1; nothing in the asm tells which library it belongs to.
   File 1 only. */
s32 return_one_stub(void) {
    return 1;
}
