// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD0D8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_renegotiate_check: starts a requested renegotiation once no data is waiting in either direction.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD0D8.c. */

typedef struct {
    char reserved00[0x8c];
    int readLeft;
    char reserved90[0x14];
    int writeLeft;
    char reserveda8[0x6c];
    int renegotiate, total_renegotiations, num_renegotiations;
} SSL3_STATE;

typedef struct {
    char reserved00[0x30];
    int state;
    char reserved34[0x20];
    SSL3_STATE *s3;
} SSL;

extern int SSL_state(SSL *);

// src: PES6 src/overlays/https/func_00BCD0D8.c func_00BCD0D8
int ssl3_renegotiate_check(SSL *s) {
    int ret = 0;
    if (s->s3->renegotiate) {
        if (((s->s3->readLeft == 0) && (s->s3->writeLeft == 0)) && (!(SSL_state(s) & (0x1000 | 0x2000)))) {
            s->state = 0x04 | (0x1000 | 0x2000);
            s->s3->renegotiate = 0;
            s->s3->num_renegotiations++;
            s->s3->total_renegotiations++;
            ret = 1;
        }
    }
    return ret;
}
