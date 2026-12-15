// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC9108.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   client_finished: builds and sends the SSL 2 CLIENT-FINISHED message, which echoes the connection identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC9108.c. */

typedef unsigned int size_t;

typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

extern void *memcpy(void *, const void *, size_t);

typedef struct ssl_st {
    unsigned char reserved_00[48];
    int state;
    unsigned char reserved_34[8];
    BUF_MEM *init_buf;
    int init_num;
    int init_off;
    unsigned char reserved_48[8];
    struct ssl2_ctx_st *s2;
    unsigned char reserved_54[116];
} SSL;

typedef struct ssl2_ctx_st {
    unsigned char reserved_00[144];
    unsigned int conn_id_length;
    unsigned char conn_id[16];
    unsigned char reserved_a4[140];
} SSL2_CTX;

extern int ssl2_do_write(SSL *s);

// src: PES6 src/overlays/https/func_00BC9108.c func_00BC9108
int client_finished(SSL *s) {
    unsigned char *p;
    if (s->state == (0x40 | 0x1000)) {
        p = (unsigned char *)s->init_buf->data;
        *(p++) = 3;
        memcpy(p, s->s2->conn_id, (unsigned int)s->s2->conn_id_length);
        s->state = 0x41 | 0x1000;
        s->init_num = s->s2->conn_id_length + 1;
        s->init_off = 0;
    }
    return ssl2_do_write(s);
}
