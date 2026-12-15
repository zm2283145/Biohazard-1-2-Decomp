// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > crypto_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small crypto functions (EVP, HMAC, R_ time/thread hooks, method
   tables). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these functions
   read. */

typedef struct {
    int type;                   /* 0x0 */
    int block_size;             /* 0x4 */
    int size;                   /* 0x8 */
} EVP_METH;

typedef struct {
    EVP_METH *meth;             /* 0x00 */
    unsigned char unk4[0x2C - 0x4];
    unsigned char iv[0x74 - 0x2C];  /* 0x2C */
    int unk74;                  /* 0x74 */
    int unk78;                  /* 0x78 */
    unsigned char unk7C[0x80 - 0x7C];
    int key_len;                /* 0x80 */
    unsigned char unk84[0x88 - 0x84];
    long ex_long;               /* 0x88 */
} EVP_CTX;

typedef struct {
    unsigned char unk0[0xC8];
    int (*function)();          /* 0xC8 */
} OP_CTX;

extern char D_00715528[];

/* the common globals */
extern char D_00718528[];

/* DH's PK method */
extern void *time_func;

void *get_common_global(void) {
    return D_00715528;
}

int crypto_sslc_ecdh_key_exch_init(void) {
    return 0;
}

int crypto_sslc_dh_set_info(void *ctx, int id) {
    return id == 1 ? 0 : 0x2722;
}

int crypto_sslc_null_key_exch_set_info(void *ctx, int id) {
    return id == 1 ? 0 : 0x2722;
}

int passwd_read_pw(void) {
    return 0;
}

void EVP_CIPHER_CTX_set_key_length(EVP_CTX *ctx, int len) {
    ctx->key_len = len;
}

long EVP_CIPHER_CTX_ex_long(EVP_CTX *ctx) {
    return ctx->ex_long;
}

void EVP_CIPHER_CTX_set_ex_long(EVP_CTX *ctx, long v) {
    ctx->ex_long = v;
}

int OP_CTX_set_function(OP_CTX *ctx, int (*f)()) {
    ctx->function = f;
    return 0;
}

int op_undef(void) {
    return 2;
}

void *PK_METH_dh(void) {
    return D_00718528;
}

void *R_time_get_func(void) {
    return time_func;
}
