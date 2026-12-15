// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > sslc_globals.c */
/* NETHTTP.BIN: functions of RSA SSL-C 2.1.0 and RCOM that keep their state in the libraries' global data instead of
   the statics of the donor sources. Only the members used here are declared. */

#include "nethttp/sslc/common_global.h"

/* SSL-C's global data (get_sslc_global). */
struct SslGlobal {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ char ssl3_enc[1];
};

/* A method table whose member at 0x54 points into the global data once it is set up. */
struct SslMethodData {
    /* 0x00 */ char unk00[0x54];
    /* 0x54 */ void *unk54;
};

/* A modular exponentiation method; a context of it starts with a pointer to it. */
struct BnMeMeth {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ int (*construct)(struct BnMeMeth *, void **);
    /* 0x14 */ void *destroy;
    /* 0x18 */ int (*set)(void *ctx, void *mod, int mode, int flags, void *extra);
};

struct BnMeCtx {
    /* 0x00 */ struct BnMeMeth *meth;
};

struct SslGlobal *get_sslc_global(void);

void ERR_put_error(int lib, int func, int reason, const char *file, int line);

int BN_num_bits(void *a);

void *BN_bnme_get(int bits, int flags);

void *DSA_new_internal(void);

void DSA_free_internal(void *);

extern struct SslMethodData SSLv23_data;

extern struct SslMethodData D_00718B60;

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default.c DSA_new
void *DSA_new(void) {
    void *(*create)(void) = get_common_global()->dsa_new;

    if (create == 0) {
        ERR_put_error(10, 104, 14, 0, 0);
        return 0;
    }
    return create();
}

// src: OPENBN ref/sslc-2.1.0/crypto/dsa/dsa_set_hooks.c DSA_enable_default_method
int DSA_enable_default_method(void) {
    struct CommonGlobal *g = get_common_global();

    g->dsa_new = DSA_new_internal;
    g->dsa_free = DSA_free_internal;
    g->dsa_size = 0;
    g->dsa_sign_setup = 0;
    g->dsa_sign = 0;
    g->dsa_verify = 0;
    g->dsa_params_dup = 0;
    return 1;
}

/* Builds a context with the constructor of meth (of the default method when meth is 0). */
// src: OPENBN ref/rcom-1.1.0/bn_me_ctx.c BN_ME_CTX_new
void *BN_ME_CTX_new(struct BnMeMeth *meth, void **out) {
    struct BnMeMeth *(*make_default)(void) = get_common_global()->bn_me_default;
    void *dummy;

    if (out == 0) {
        out = &dummy;
    }
    if (meth == 0) {
        meth = make_default();
    }
    if (meth->construct(meth, out) != 0) {
        return 0;
    }
    return *out;
}

/* With mode 1, unless flags has 1, chooses the method again for the size of mod; then sets the context up. */
// src: OPENBN ref/rcom-1.1.0/bn_me_ctx.c BN_ME_CTX_set
int BN_ME_CTX_set(struct BnMeCtx *ctx, void *mod, int mode, int flags, void *extra) {
    struct BnMeMeth *(*make_default)(void) = get_common_global()->bn_me_default;
    struct BnMeMeth *(*getter)(void);

    if (mode == 1 && ctx->meth != 0 && !(flags & 1)) {
        getter = (struct BnMeMeth * (*)(void)) BN_bnme_get(BN_num_bits(mod), 2);
        if (getter != 0) {
            ctx->meth = getter();
        } else {
            ctx->meth = make_default();
        }
    }
    return ctx->meth->set(ctx, mod, mode, flags, extra);
}

void ssl23_data_init(void) {
    struct SslGlobal *g = get_sslc_global();

    if (SSLv23_data.unk54 == 0) {
        SSLv23_data.unk54 = g->ssl3_enc;
    }
}

void ssl2_data_init(void) {
    struct SslGlobal *g = get_sslc_global();

    if (D_00718B60.unk54 == 0) {
        D_00718B60.unk54 = g->ssl3_enc;
    }
}
