// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD9518.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_SESSION_list_remove: unlinks a session from the context's cache list, whose end links point at the context's
   head and tail fields.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9518.c. */

typedef struct ssl_session_st {
    unsigned char reserved_00[196];
    struct ssl_session_st *prev;
    struct ssl_session_st *next;
} SSL_SESSION;

typedef struct ssl_ctx_st {
    unsigned char reserved_00[40];
    struct ssl_session_st *session_cache_head;
    struct ssl_session_st *session_cache_tail;
    unsigned char reserved_30[144];
} SSL_CTX;

// src: PES6 src/overlays/https/func_00BD9518.c func_00BD9518
void SSL_SESSION_list_remove(SSL_CTX *ctx, SSL_SESSION *s) {
    if ((s->next == ((void *)0)) || (s->prev == ((void *)0))) {
        return;
    }
    if (s->next == ((SSL_SESSION *)(&ctx->session_cache_tail))) {
        if (s->prev == ((SSL_SESSION *)(&ctx->session_cache_head))) {
            ctx->session_cache_head = (void *)0;
            ctx->session_cache_tail = (void *)0;
        } else {
            ctx->session_cache_tail = s->prev;
            s->prev->next = (SSL_SESSION *)(&ctx->session_cache_tail);
        }
    } else {
        if (s->prev == ((SSL_SESSION *)(&ctx->session_cache_head))) {
            ctx->session_cache_head = s->next;
            s->next->prev = (SSL_SESSION *)(&ctx->session_cache_head);
        } else {
            s->next->prev = s->prev;
            s->prev->next = s->next;
        }
    }
    s->prev = (s->next = (void *)0);
}
