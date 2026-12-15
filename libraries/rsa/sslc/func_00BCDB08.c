// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCDB08.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_set_bio: sets the read and write BIOs, freeing the old ones and detaching the handshake buffer first.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDB08.c. */

typedef struct bio_st {
    unsigned char reserved_00[36];
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;

extern void BIO_free_all(BIO *a);

typedef struct ssl_st {
    unsigned char reserved_00[12];
    BIO *rbio;
    BIO *wbio;
    BIO *bbio;
    unsigned char reserved_18[152];
} SSL;

// src: PES6 src/overlays/https/func_00BCDB08.c func_00BCDB08
void SSL_set_bio(SSL *s, BIO *rbio, BIO *wbio) {
    if (s->bbio != ((void *)0)) {
        if (s->wbio == s->bbio) {
            s->wbio = s->wbio->next_bio;
            s->bbio->next_bio = (void *)0;
        }
    }
    if ((s->rbio != ((void *)0)) && (s->rbio != rbio)) {
        BIO_free_all(s->rbio);
    }
    if (((s->wbio != ((void *)0)) && (s->wbio != wbio)) && (s->rbio != s->wbio)) {
        BIO_free_all(s->wbio);
    }
    s->rbio = rbio;
    s->wbio = wbio;
}
