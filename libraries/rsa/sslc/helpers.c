// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > helpers.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small helpers (method calls, null-checked getters, reference counts,
   feature flags). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these
   functions read. */

void R_locked_add(int *p, int amount, int type, const char *file, int line);
void ssl23_data_init(void);
void ssl2_data_init(void);
extern char D_0071F558[];       /* "./ssl/../ssl/ssl_sess.c" */
extern char SSLv23_data[];
extern char D_00718B60[];
extern int D_00719270;          /* SSL-C feature flags */

typedef struct {
    unsigned char unk0[0x14];
    int (*fn14)();              /* 0x14 */
    int (*fn18)();              /* 0x18 */
} METHOD_TABLE;

typedef struct {
    METHOD_TABLE *meth;         /* 0x0 */
} METHOD_CTX;

typedef struct {
    unsigned char unk0[0x8];
    int count;                  /* 0x08 */
} CLEANUP_TARGET;

typedef struct {
    unsigned char unk0[0x98];
    int references;             /* 0x98 */
} SSL_SESSION;

/* what the name accessors below read */
typedef struct {
    void *unk0;
    void *entries;              /* 0x4 */
} X509_NAME;

typedef struct {
    void *unk0;
    void *object;               /* 0x4 */
    void *value;                /* 0x8 */
} X509_NAME_ENTRY;

int EVP_Cipher(METHOD_CTX *ctx, unsigned char *out, const unsigned char *in, unsigned int inl) {
    return ctx->meth->fn14(ctx, out, in, inl);
}

void cleanup2(void **a) {
    ((CLEANUP_TARGET *)a[1])->count++;
}

void SSL_SESSION_reference_inc(SSL_SESSION *s) {
    R_locked_add(&s->references, 1, 14, D_0071F558, 0x18F); /* lock 14: SSL_SESSION */
}

void *sslv23_base_method(void) {
    ssl23_data_init();
    return SSLv23_data;
}

void *sslv2_base_method(void) {
    ssl2_data_init();
    return D_00718B60;
}

int SSL_feature_set(long f) {
    D_00719270 |= (int)f;
    return 1;
}

int SSL_feature_clear(long f) {
    D_00719270 &= ~(int)f;
    return 1;
}

int SSL_feature_test(long f) {
    return D_00719270 & (int)f;
}

void *X509_NAME_get_entries(X509_NAME *name) {
    if (name == 0) {
        return 0;
    }
    return name->entries;
}

void *X509_NAME_ENTRY_get_object(X509_NAME_ENTRY *entry) {
    if (entry == 0) {
        return 0;
    }
    return entry->object;
}

void *X509_NAME_ENTRY_get_data(X509_NAME_ENTRY *entry) {
    if (entry == 0) {
        return 0;
    }
    return entry->value;
}

int bcd_to_int(unsigned char *p) {
    return (*p >> 4) * 10 + (*p & 0xF);
}

/* likely: bcd_to_int (high; the same instructions, a second copy that sceGetTime calls; name held: already a symbol of
   the game) */
int decode_one_packed_bcd_byte_without_digit_validation(unsigned char *p) {
    return (*p >> 4) * 10 + (*p & 0xF);
}
