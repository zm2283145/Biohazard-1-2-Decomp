// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: the SSL / SSL_CTX / SSL_SESSION accessors and the protocol methods'
   small entries. Names from the game's symbol lists (MH1's symbols); the layouts below are only what these
   functions read. */

typedef struct {
    unsigned char unk0[0x48];
    int pending;                /* 0x48 */
} SSL2_STATE;

typedef struct {
    unsigned char unk0[0x98];
    int (*app_verify_cb)();     /* 0x98 */
    char *app_verify_arg;       /* 0x9C */
    unsigned char unkA0[0xA8 - 0xA0];
    int verify_depth;           /* 0xA8 */
    int verify_mode;            /* 0xAC */
    int (*verify_cb)();         /* 0xB0 */
} SSL_CTX;

typedef struct {
    int version;                /* 0x00 */
    unsigned char unk4[0x2C - 0x4];
    int shutdown;               /* 0x2C */
    unsigned char unk30[0x50 - 0x30];
    SSL2_STATE *s2;             /* 0x50 */
    unsigned char unk54[0x58 - 0x54];
    int read_ahead;             /* 0x58 */
    int hit;                    /* 0x5C */
    unsigned char unk60[0xB0 - 0x60];
    void *session;              /* 0xB0 */
    int verify_mode;            /* 0xB4 */
    int verify_depth;           /* 0xB8 */
    int (*verify_cb)();         /* 0xBC */
    void (*info_cb)();          /* 0xC0 */
    void (*alert_info_cb)();    /* 0xC4 */
    char *alert_info_arg;       /* 0xC8 */
    void (*app_data_cb)();      /* 0xCC */
    char *app_data_arg;         /* 0xD0 */
    unsigned char unkD4[0xDC - 0xD4];
    SSL_CTX *ctx;               /* 0xDC */
    unsigned char unkE0[0xE8 - 0xE0];
    long verify_result;         /* 0xE8 */
} SSL;

typedef struct {
    unsigned char unk0[0x14];
    unsigned char master_key[0x44 - 0x14];  /* 0x14 */
    int session_id_length;      /* 0x44 */
} SSL_SESSION;

int ssl_undefined_function();

void *D_00719950[26] = {
    0, 0, 0, 0, (void *)ssl_undefined_function, (void *)ssl_undefined_function, (void *)ssl_undefined_function,
    (void *)ssl_undefined_function, (void *)ssl_undefined_function, (void *)ssl_undefined_function, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* SSL-C's globals */
int ssl2_num_ciphers(void) {
    return 8;
}

int SSL_get_verify_mode(SSL *s) {
    return s->verify_mode;
}

int SSL_get_verify_depth(SSL *s) {
    return s->verify_depth;
}

void SSL_set_verify(SSL *s, int mode, int (*cb)()) {
    s->verify_mode = mode;
    s->verify_cb = cb;
}

void SSL_set_verify_depth(SSL *s, int depth) {
    s->verify_depth = depth;
}

SSL_CTX *SSL_get_SSL_CTX(SSL *s) {
    return s->ctx;
}

void SSL_set_info_cb(SSL *s, void (*cb)()) {
    s->info_cb = cb;
}

void SSL_set_alert_info_cb(SSL *s, void (*cb)(), char *arg) {
    s->alert_info_cb = cb;
    s->alert_info_arg = arg;
}

void SSL_set_verify_result(SSL *s, long r) {
    s->verify_result = r;
}

long SSL_get_verify_result(SSL *s) {
    return s->verify_result;
}

void SSL_load_error_strings(void) {
}

void *SSL_get_session(SSL *s) {
    return s->session;
}

unsigned char *SSL_SESSION_get_master_key(SSL_SESSION *s) {
    return s->master_key;
}

int SSL_SESSION_get_session_id_length(SSL_SESSION *s) {
    return s->session_id_length;
}

void *get_sslc_global(void) {
    return D_00719950;
}

void *null_cb(void *x) {
    return x;
}
