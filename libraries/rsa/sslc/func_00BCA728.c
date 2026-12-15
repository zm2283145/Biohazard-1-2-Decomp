// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BCA728.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_get_finished: receives FINISHED after the cipher change and checks it against the expected digests, with an
   alert on failure.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA728.c. */

#include "nethttp/sslc/err.h"

typedef unsigned int size_t;

typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

typedef struct stack_st STACK;

typedef struct dh_st DH;

typedef struct env_md_st EVP_MD;

typedef struct evp_cipher_st EVP_CIPHER;

extern int memcmp_call(const void *, const void *, size_t);

typedef struct comp_method_st COMP_METHOD;

typedef struct ssl_cipher_st SSL_CIPHER;

typedef struct ssl_method_st {
    unsigned char reserved_00[84];
    struct ssl3_enc_method *ssl3_enc;
} SSL_METHOD;

typedef struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[48];
    BUF_MEM *init_buf;
    unsigned char reserved_40[20];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;

typedef struct ssl3_ctx_st {
    unsigned char reserved_00[256];
    int change_cipher_spec;
    unsigned char reserved_104[36];
    struct {
        unsigned char finish_md[(16 + 20) * 2];
        unsigned long message_size;
        int message_type;
        SSL_CIPHER *new_cipher;
        DH *dh;
        int next_state;
        int reuse_message;
        int cert_req;
        int ctype_num;
        char ctype[7];
        STACK *ca_names;
        int use_rsa_tmp;
        int key_block_length;
        unsigned char *key_block;
        EVP_CIPHER *new_sym_enc;
        EVP_MD *new_hash;
        COMP_METHOD *new_compression;
        int cert_request;
    } tmp;
    unsigned char reserved_1c0[432];
} SSL3_CTX;

typedef struct ssl3_enc_method {
    unsigned char reserved_00[24];
    int finish_mac_length;
    unsigned char reserved_1c[56];
} SSL3_ENC_METHOD;

extern void ssl3_send_alert(SSL *s, int level, int desc);

extern long ssl3_get_message(SSL *s, int st1, int stn, int mt, long max, int *ok);

// src: PES6 src/overlays/https/func_00BCA728.c func_00BCA728
int ssl3_get_finished(SSL *s, int a, int b) {
    int al;
    int i;
    int ok;
    long n;
    unsigned char *p;
    n = ssl3_get_message(s, a, b, 20, 64, &ok);
    if (!ok) {
        return (int)n;
    }
    if (!s->s3->change_cipher_spec) {
        al = 10;
        ERR_put_error(20, 140, 154, (void *)0, 0);
        goto f_err;
    }
    s->s3->change_cipher_spec = 0;
    p = (unsigned char *)s->init_buf->data;
    i = s->method->ssl3_enc->finish_mac_length;
    if (i != n) {
        al = 50;
        ERR_put_error(20, 140, 111, (void *)0, 0);
        goto f_err;
    }
    if (memcmp_call(p, (char *)(&s->s3->tmp.finish_md[0]), i) != 0) {
        al = 51;
        ERR_put_error(20, 140, 149, (void *)0, 0);
        goto f_err;
    }
    return 1;
f_err:
    ssl3_send_alert(s, 2, al);

    return -1;
}
