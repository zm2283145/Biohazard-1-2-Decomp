/* NETHTTP.BIN: the context RSA SSL-C's layer over RCOM passes around, as far as the small functions here reach it
   (lib/sslc_own/crypto_bridge.c has the rest it uses). */
#ifndef NETHTTP_SSLC_CRYPTO_CTX_H
#define NETHTTP_SSLC_CRYPTO_CTX_H

#include "http/types_5.h"

typedef struct sslc_crypto_ctx_st {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ s32 data; /* the digest, cipher or public-key context behind it */
} SslcCryptoCtx;

#endif
