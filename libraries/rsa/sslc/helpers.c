// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > helpers.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: small helpers (method calls, null-checked getters, reference counts,
   feature flags). Names from the game's symbol lists (MH1's symbols); the layouts below are only what these
   functions read. */

void R_locked_add(int *p, int amount, int type, const char *file, int line);
void ssl23_data_init(void);
void ssl2_data_init(void);
extern char D_0071F558[];       /* "./ssl/../ssl/ssl_sess.c" */
extern int D_00719270[];          /* SSL-C feature flags */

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

#ifdef VERSION_F2
char SSLv23_data[96] = {
    1, 3, 0, 0, -88, -104, 111, 0, -8, -104, 111, 0, -16, -104, 111, 0, 88, -44, 110, 0, 88, -44, 110, 0, 56, 100,
    110, 0, 88, -44, 110, 0, 24, 101, 110, 0, 88, -44, 110, 0, 88, -44, 110, 0, -88, -41, 110, 0, -32, -87, 110, 0,
    -16, -85, 110, 0, -104, 99, 110, 0, 0, 100, 110, 0, -32, 98, 110, 0, 24, 99, 110, 0, 72, 99, 110, 0, -120, -44,
    110, 0, -24, 98, 110, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_00718B60[92] = {
    2, 0, 0, 0, -8, -123, 110, 0, -48, -122, 110, 0, 96, -122, 110, 0, 88, -44, 110, 0, 88, -44, 110, 0, -40, -32,
    110, 0, -120, -32, 110, 0, 0, -24, 110, 0, -56, -120, 110, 0, -88, -41, 110, 0, -88, -41, 110, 0, 80, -121, 110,
    0, 88, -121, 110, 0, 96, -121, 110, 0, 120, -120, 110, 0, -24, -123, 110, 0, -88, -123, 110, 0, -80, -123, 110, 0,
    -120, -44, 110, 0, 120, -123, 110, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#else
char SSLv23_data[96] = {
    1, 3, 0, 0, -88, -88, 112, 0, -8, -88, 112, 0, -16, -88, 112, 0, 88, -28, 111, 0, 88, -28, 111, 0, 56, 116, 111,
    0, 88, -28, 111, 0, 24, 117, 111, 0, 88, -28, 111, 0, 88, -28, 111, 0, -88, -25, 111, 0, -32, -71, 111, 0, -16,
    -69, 111, 0, -104, 115, 111, 0, 0, 116, 111, 0, -32, 114, 111, 0, 24, 115, 111, 0, 72, 115, 111, 0, -120, -28,
    111, 0, -24, 114, 111, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_00718B60[92] = {
    2, 0, 0, 0, -8, -107, 111, 0, -48, -106, 111, 0, 96, -106, 111, 0, 88, -28, 111, 0, 88, -28, 111, 0, -40, -16,
    111, 0, -120, -16, 111, 0, 0, -8, 111, 0, -56, -104, 111, 0, -88, -25, 111, 0, -88, -25, 111, 0, 80, -105, 111, 0,
    88, -105, 111, 0, 96, -105, 111, 0, 120, -104, 111, 0, -24, -107, 111, 0, -88, -107, 111, 0, -80, -107, 111, 0,
    -120, -28, 111, 0, 120, -107, 111, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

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
    D_00719270[0] |= (int)f;
    return 1;
}

int SSL_feature_clear(long f) {
    D_00719270[0] &= ~(int)f;
    return 1;
}

int SSL_feature_test(long f) {
    return D_00719270[0] & (int)f;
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

int D_00719270[4] = {
    0, 0, 1, 0,
};
