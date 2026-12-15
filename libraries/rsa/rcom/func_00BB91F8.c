// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BB91F8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   OP_CTX_decode: parses BER input at the context's position, remembering where it was when the position moved. */

#include "http/types_5.h"

typedef struct {
    u8 reserved00[8];
    s32 value;
    u8 reserved0c[0xc4];
    s32 previous;
} BufferOperation;

extern s32 BER_parse(s32 *value, void *buffer, s32 length, s32 mode);

// src: PES6 src/overlays/https/func_00BB91F8.c func_00BB91F8
s32 OP_CTX_decode(BufferOperation *op, void *buffer, s32 length, s32 mode) {
    s32 before = op->value;
    s32 result = BER_parse(&op->value, buffer, length, mode);
    if (result == 0 && before != op->value) {
        op->previous = before;
    }
    return result;
}
