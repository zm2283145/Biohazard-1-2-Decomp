// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCCFB8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_peek: returns buffered application data without consuming it, reading a record first if none is held.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCCFB8.c. */

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct ssl_st {
    unsigned char reserved_00[84];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;

typedef struct ssl3_record_st {
    int type;
    unsigned int length;
    unsigned int off;
    unsigned char *data;
    unsigned char *input;
    unsigned char *comp;
} SSL3_RECORD;

typedef struct ssl3_ctx_st {
    unsigned char reserved_00[180];
    SSL3_RECORD rrec;
    unsigned char reserved_cc[660];
} SSL3_CTX;

extern int ssl3_read(SSL *s, char *buf, int len);

// src: PES6 src/overlays/https/func_00BCCFB8.c func_00BCCFB8
int ssl3_peek(SSL *s, char *buf, int len) {
    SSL3_RECORD *rr;
    int n;
    rr = &s->s3->rrec;
    if ((rr->length == 0) || (rr->type != 23)) {
        n = ssl3_read(s, buf, 1);
        if (n <= 0) {
            return n;
        }
        rr->length++;
        rr->off--;
    }
    if (((unsigned int)len) > rr->length) {
        n = rr->length;
    } else {
        n = len;
    }
    memcpy(buf, &rr->data[rr->off], (unsigned int)n);
    return n;
}
