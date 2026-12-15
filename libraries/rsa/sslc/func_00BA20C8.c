// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA20C8.c */
/* NETHTTP.BIN: library code: buffer_write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA20C8.c. */

extern void BIO_clear_retry_flags(struct bio_st *);

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;

typedef struct bio_f_buffer_ctx_struct {
    unsigned char reserved_00[4];
    int obuf_size;
    unsigned char reserved_08[12];
    char *obuf;
    int obuf_len;
    int obuf_off;
} BIO_F_BUFFER_CTX;

extern int BIO_write(BIO *b, char *data, int len);

extern void BIO_copy_next_retry(BIO *b);

/* @bug: new bytes are copied to obuf[obuf_len] although the pending ones start at obuf_off, so with an offset they
   overwrite bytes not yet written (as SSLeay 0.9.1b does). */
// src: PES6 src/overlays/https/func_00BA20C8.c func_00BA20C8
int buffer_write(BIO *b, char *in, int inl) {
    int i;
    int num = 0;
    BIO_F_BUFFER_CTX *ctx;
    if ((in == 0) || (inl <= 0)) {
        return 0;
    }
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    if ((ctx == 0) || (b->next_bio == 0)) {
        return 0;
    }
    BIO_clear_retry_flags(b);
start:
    i = ctx->obuf_size - (ctx->obuf_len + ctx->obuf_off);

    if (i >= inl) {
        memcpy(&ctx->obuf[ctx->obuf_len], in, inl);
        ctx->obuf_len += inl;
        return num + inl;
    }
    if (ctx->obuf_len != 0) {
        if (i > 0) {
            memcpy(&ctx->obuf[ctx->obuf_len], in, i);
            in += i;
            inl -= i;
            num += i;
            ctx->obuf_len += i;
        }
        for (;;) {
            i = BIO_write(b->next_bio, &ctx->obuf[ctx->obuf_off], ctx->obuf_len);
            if (i <= 0) {
                BIO_copy_next_retry(b);
                if (i < 0) {
                    return (num > 0) ? (num) : (i);
                }
                if (i == 0) {
                    return num;
                }
            }
            ctx->obuf_off += i;
            ctx->obuf_len -= i;
            if (ctx->obuf_len == 0) {
                break;
            }
        }
    }
    ctx->obuf_off = 0;
    while (inl >= ctx->obuf_size) {
        i = BIO_write(b->next_bio, in, inl);
        if (i <= 0) {
            BIO_copy_next_retry(b);
            if (i < 0) {
                return (num > 0) ? (num) : (i);
            }
            if (i == 0) {
                return num;
            }
        }
        num += i;
        in += i;
        inl -= i;
        if (inl == 0) {
            return num;
        }
    }

    goto start;
}
