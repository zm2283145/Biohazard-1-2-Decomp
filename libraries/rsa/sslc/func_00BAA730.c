// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA730.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BUF_MEM_consume.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA730.c. */

#include "http/m2c.h"

/* BUF_MEM, with its data as the address the copies take */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 data;
} BufMem;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memcpy_call(s32, s32, s32) __asm__("memcpy");

// src: PES6 src/overlays/https/func_00BAA730.c func_00BAA730
s32 BUF_MEM_consume(BufMem *buf, s32 out, s32 length) {
    s32 data;
    s32 available;

    available = buf->length;
    if (length < available) {
        if (out != 0) {
            memcpy_call(out, buf->data, length);
        }
        data = buf->data;
        memcpy_call(data, data + length, buf->length - length);
        buf->length = (s32)(buf->length - length);
    } else {
        if (out != 0) {
            memcpy_call(out, buf->data, available);
        }
        buf->length = 0;
    }
    return length;
}
