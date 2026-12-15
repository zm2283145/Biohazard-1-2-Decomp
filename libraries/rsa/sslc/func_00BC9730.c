// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BC9730.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   get_server_finished: reads SSL 2's SERVER-FINISHED (or a certificate request) and records or checks the session
   identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC9730.c. */

typedef struct SSL SSL;

typedef void (*InfoCallback)(SSL *, int, int);

typedef struct {
    char reserved00[0x7c];
    InfoCallback info;
} SSL_CTX;

typedef struct {
    int length;
    char *data;
} BUF_MEM;

typedef struct {
    char reserved00[0x44];
    int session_id_length;
    unsigned char session_id[32];
} SSL_SESSION;

extern struct SSL {
    char reserved00[0x30];
    int state;
    char reserved34[8];
    BUF_MEM *init_buf;
    int init_num;
    char reserved44[0x18];
    int hit;
    char reserved60[0x50];
    SSL_SESSION *session;
    char reservedb4[0xc];
    InfoCallback info;
    char reservedc4[0x18];
    SSL_CTX *ctx;
    char reservede0[0x20];
    unsigned long options;
};

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, unsigned int) __asm__("memcmp");

extern int ssl2_read(SSL *, char *, int), ssl2_part_read(SSL *, int, int);

extern void ERR_put_error(int, int, int, char *, int), ssl2_return_error(SSL *, int);

extern void *memcpy(void *, const void *, unsigned int);

extern int memcmp_call(const void *, const void *, unsigned int);

// src: PES6 src/overlays/https/func_00BC9730.c func_00BC9730
int get_server_finished(SSL *s) {
    unsigned char *buf;
    unsigned char *p;
    int i;
    buf = (unsigned char *)s->init_buf->data;
    p = buf;
    if (s->state == (0x70 | 0x1000)) {
        i = ssl2_read(s, (char *)(&buf[s->init_num]), 1 - s->init_num);
        if (i < (1 - s->init_num)) {
            return ssl2_part_read(s, 108, i);
        }
        s->init_num = i;
        if ((*p) == 7) {
            InfoCallback cb;
            s->state = 0x1091;
            if (s->info) {
                cb = s->info;
            } else if (s->ctx->info) {
                cb = s->ctx->info;
            } else {
                cb = 0;
            }
            if (cb) {
                cb(s, 0x1001, 1);
            }
            s->state = 0x50 | 0x1000;
            return 1;
        } else if ((*p) != 6) {
            if (p[0] != 0) {
                ssl2_return_error(s, 0x0000);
                ERR_put_error(20, 108, 212, (void *)0, 0);
            } else {
                ERR_put_error(20, 108, 200, (void *)0, 0);
            }
            return -1;
        }
        s->state = 0x03;
        s->init_num = 0;
    }
    i = ssl2_read(s, (char *)(&buf[s->init_num]), 16 - s->init_num);
    if (i < (16 - s->init_num)) {
        return ssl2_part_read(s, 108, i);
    }
    if (!s->hit) {
        s->session->session_id_length = 16;
        memcpy(s->session->session_id, p, 16);
    } else {
        if (!(s->options & 0x00000001L)) {
            if (memcmp_call(buf, s->session->session_id, (unsigned int)s->session->session_id_length) != 0) {
                ssl2_return_error(s, 0x0000);
                ERR_put_error(20, 108, 231, (void *)0, 0);
                return -1;
            }
        }
    }
    return 1;
}
