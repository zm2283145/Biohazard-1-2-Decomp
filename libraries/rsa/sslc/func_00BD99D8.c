// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD99D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: sk_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD99D8.c. */

#include "http/m2c.h"

/* SSLeay's stack, with its data as the address the copies take */
typedef struct {
    /* 0x00 */ s32 num;
    /* 0x04 */ s32 data;
    /* 0x08 */ s32 sorted;
    /* 0x0C */ s32 num_alloc;
    /* 0x10 */ s32 comp;
} StackWords;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memcpy_call(s32, s32, s32) __asm__("memcpy");

s32 R_realloc(s32, s32, M2C_UNK);

void *sk_new(s32);

// src: PES6 src/overlays/https/func_00BD99D8.c func_00BD99D8
void *sk_dup(void *stack) {
    s32 data;
    void *copy;

    copy = sk_new(((StackWords *)stack)->comp);
    if (copy != NULL) {
        data = R_realloc(((StackWords *)copy)->data, ((StackWords *)stack)->num_alloc * 4, 0);
        if (data != 0) {
            ((StackWords *)copy)->data = data;
            ((StackWords *)copy)->num = (s32)((StackWords *)stack)->num;
            memcpy_call(data, ((StackWords *)stack)->data, ((StackWords *)stack)->num * 4);
            ((StackWords *)copy)->sorted = (s32)((StackWords *)stack)->sorted;
            ((StackWords *)copy)->num_alloc = (s32)((StackWords *)stack)->num_alloc;
            ((StackWords *)copy)->comp = (s32)((StackWords *)stack)->comp;
            return copy;
        }
    }
    return NULL;
}
