// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCCED8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_read: reads application data, trying once more as a handshake when the first attempt was interrupted by
   renegotiation.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCCED8.c. */

extern int *__errno(void);

extern unsigned long ERR_get_error(void);

typedef struct ssl_st {
    unsigned char reserved_00[28];
    int in_handshake;
    unsigned char reserved_20[52];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;

typedef struct ssl3_ctx_st {
    unsigned char reserved_00[276];
    int renegotiate;
    unsigned char reserved_118[8];
    int in_read_app_data;
    unsigned char reserved_124[572];
} SSL3_CTX;

extern int ssl3_read_bytes(SSL *s, int type, char *buf, int len);

extern int ssl3_renegotiate_check(SSL *s);

// src: PES6 src/overlays/https/func_00BCCED8.c func_00BCCED8
int ssl3_read(SSL *s, char *buf, int len) {
    int ret;
    *__errno() = 0;
    if (s->s3->renegotiate) {
        ssl3_renegotiate_check(s);
    }
    s->s3->in_read_app_data = 1;
    ret = ssl3_read_bytes(s, 23, buf, len);
    if ((ret == (-1)) && (s->s3->in_read_app_data == 0)) {
        ERR_get_error();
        s->s3->in_read_app_data = 0;
        s->in_handshake++;
        ret = ssl3_read_bytes(s, 23, buf, len);
        s->in_handshake--;
    } else {
        s->s3->in_read_app_data = 0;
    }
    return ret;
}
