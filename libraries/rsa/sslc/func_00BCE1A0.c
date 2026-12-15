// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCE1A0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_get_ciphers_by_id: the connection's cipher list sorted by identifier, or the context's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE1A0.c. */

typedef struct stack_st STACK;

typedef struct ssl_ctx_st {
    unsigned char reserved_00[20];
    STACK *cipher_list_by_id;
    unsigned char reserved_18[168];
} SSL_CTX;

typedef struct ssl_st {
    unsigned char reserved_00[100];
    STACK *cipher_list_by_id;
    unsigned char reserved_68[116];
    SSL_CTX *ctx;
} SSL;

// src: PES6 src/overlays/https/func_00BCE1A0.c func_00BCE1A0
STACK *ssl_get_ciphers_by_id(SSL *s) {
    if ((s != ((void *)0)) && (s->cipher_list_by_id != ((void *)0))) {
        return s->cipher_list_by_id;
    } else if (((s != ((void *)0)) && (s->ctx != ((void *)0))) && (s->ctx->cipher_list_by_id != ((void *)0))) {
        return s->ctx->cipher_list_by_id;
    }
    return (void *)0;
}
