// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA26F8.c */
/* NETHTTP.BIN: library code: buffer_gets.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA26F8.c. */

extern void BIO_clear_retry_flags(struct bio_st *);

typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;

typedef struct bio_f_buffer_ctx_struct {
    int ibuf_size;
    unsigned char reserved_04[4];
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    unsigned char reserved_14[12];
} BIO_F_BUFFER_CTX;

extern int BIO_read(BIO *b, char *data, int len);

extern void BIO_copy_next_retry(BIO *b);

/* @bug: size is lowered before it is compared with i, so a line can be cut where the two happen to be equal. */
// src: PES6 src/overlays/https/func_00BA26F8.c func_00BA26F8
int buffer_gets(BIO *b, char *buf, int size) {
    BIO_F_BUFFER_CTX *ctx;
    int num = 0;
    int i;
    int flag;
    char *p;
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    size--;
    BIO_clear_retry_flags(b);
    for (;;) {
        if (ctx->ibuf_len > 0) {
            p = &ctx->ibuf[ctx->ibuf_off];
            flag = 0;
            for (i = 0; (i < ctx->ibuf_len) && (i < size); i++) {
                *(buf++) = p[i];
                if (p[i] == '\n') {
                    flag = 1;
                    i++;
                    break;
                }
            }

            num += i;
            size -= i;
            ctx->ibuf_len -= i;
            ctx->ibuf_off += i;
            if (flag || (i == size)) {
                *buf = '\0';
                return num;
            }
        } else {
            i = BIO_read(b->next_bio, ctx->ibuf, ctx->ibuf_size);
            if (i <= 0) {
                BIO_copy_next_retry(b);
                if (i < 0) {
                    return (num > 0) ? (num) : (i);
                }
                if (i == 0) {
                    return num;
                }
            }
            ctx->ibuf_len = i;
            ctx->ibuf_off = 0;
        }
    }
}
