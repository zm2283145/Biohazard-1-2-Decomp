// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCA830.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_send_change_cipher_spec: builds the one-byte change cipher spec record (once, in state a) and sends it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA830.c. */

typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

typedef struct ssl_st {
    unsigned char reserved_00[48];
    int state;
    unsigned char reserved_34[8];
    BUF_MEM *init_buf;
    int init_num;
    int init_off;
    unsigned char reserved_48[128];
} SSL;

extern int ssl3_do_write(SSL *s, int type);

// src: PES6 src/overlays/https/func_00BCA830.c func_00BCA830
int ssl3_send_change_cipher_spec(SSL *s, int a, int b) {
    unsigned char *p;
    if (s->state == a) {
        p = (unsigned char *)s->init_buf->data;
        *p = 1;
        s->init_num = 1;
        s->init_off = 0;
        s->state = b;
    }
    return ssl3_do_write(s, 20);
}
