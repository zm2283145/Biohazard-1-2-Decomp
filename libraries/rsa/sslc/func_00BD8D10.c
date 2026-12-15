// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD8D10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_CTX_add_session.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8D10.c. */

extern char D_0071F558[];

typedef struct lhash_st LHASH;

extern char *lh_insert(LHASH *lh, char *data);

extern void R_lock_ctrl(int mode, int type, char *file, int line);

extern int R_locked_add(int *pointer, int amount, int type, char *file, int line);

typedef struct ssl_ctx_st SSL_CTX;

typedef struct ssl_session_st {
    unsigned char reserved_00[152];
    int references;
    unsigned char reserved_9c[60];
} SSL_SESSION;

extern struct ssl_ctx_st {
    unsigned char reserved_00[28];
    struct lhash_st *sessions;
    unsigned char reserved_20[12];
    struct ssl_session_st *session_cache_tail;
    unsigned char reserved_30[28];
    struct {
        int sess_connect;
        int sess_connect_renegotiate;
        int sess_connect_good;
        int sess_accept;
        int sess_accept_renegotiate;
        int sess_accept_good;
        int sess_miss;
        int sess_timeout;
        int sess_cache_full;
        int sess_hit;
        int sess_cb_hit;
    } stats;
    unsigned char reserved_78[80];
};

extern long SSL_CTX_ctrl(SSL_CTX *ctx, int cmd, long larg, char *parg);

extern int ssl_ctx_remove_session_nolock(SSL_CTX *ctx, SSL_SESSION *c);

extern void SSL_SESSION_free(SSL_SESSION *ss);

extern void SSL_SESSION_list_add(SSL_CTX *ctx, SSL_SESSION *s);

/* @bug: while the cache is over its size and session_cache_tail is null, the loop never ends. */
// src: PES6 src/overlays/https/func_00BD8D10.c func_00BD8D10
int SSL_CTX_add_session(SSL_CTX *ctx, SSL_SESSION *c) {
    int ret = 0;
    SSL_SESSION *s;
    R_locked_add(&c->references, 1, 14, D_0071F558, 281);
    R_lock_ctrl(1 | 8, 12, D_0071F558, 283);
    s = (SSL_SESSION *)lh_insert(ctx->sessions, (char *)c);
    if (s == ((void *)0)) {
        SSL_SESSION_list_add(ctx, c);
    }
    if (s != ((void *)0)) {
        SSL_SESSION_free(s);
        ret = 0;
    } else {
        ret = 1;
        if (SSL_CTX_ctrl(ctx, 43, 0, (void *)0) > 0) {
            while (SSL_CTX_ctrl(ctx, 20, 0, (void *)0) > SSL_CTX_ctrl(ctx, 43, 0, (void *)0)) {
                if (!ctx->session_cache_tail) {
                    continue;
                }
                if (!ssl_ctx_remove_session_nolock(ctx, ctx->session_cache_tail)) {
                    break;
                } else {
                    ctx->stats.sess_cache_full++;
                }
            }
        }
    }
    R_lock_ctrl(2 | 8, 12, D_0071F558, 319);
    return ret;
}
