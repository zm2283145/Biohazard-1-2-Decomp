// cc: ee-gcc2.9-991111 -O2
/* BOTH GAMES | libraries > rsa > rcom > func_00BB9048.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   OP_CTX_init_meth: clears a coder context, starts its BER item stack and sets its operation table. */

#include "http/types_5.h"

typedef struct {
    s32 first, second, id, flags;
} OpItemStack;

typedef struct OpMethods OpMethods;

typedef struct {
    const OpMethods *methods;
    u32 reserved04;
    OpItemStack context;
    u8 reserved18[0xe8 - 0x18];
} OpContext;

extern void *memset(void *dst, s32 value, u32 size);

extern void BER_ITEMS_SK_init(OpItemStack *state, s32 id, s32 first, s32 second);

// src: PES6 src/overlays/https/func_00BB9048.c func_00BB9048
void OP_CTX_init_meth(OpContext *context, const OpMethods *methods) {
    memset(context, 0, sizeof(*context));
    BER_ITEMS_SK_init(&context->context, 0, 0, 0);
    context->methods = methods;
}
