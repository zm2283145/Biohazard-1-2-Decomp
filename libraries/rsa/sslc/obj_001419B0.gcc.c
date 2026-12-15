// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001419B0.gcc.c */
/* NETHTTP.BIN: small getters of SSL-C's connections and certificate verification.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001419B0.gcc.c. */

/* a connection, as far as these reach it */
typedef struct {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ int rwstate;
    /* 0x1C */ char unk_1C[0x10];
    /* 0x2C */ int shutdown;
    /* 0x30 */ int state;
    /* 0x34 */ char unk_34[0x98];
    /* 0xCC */ void (*app_data_cb)();
} SSL;

/* a certificate verification's state, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ void *current_cert;
} X509_STORE_CTX;

// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A28
int SSL_want(const SSL *s) {
    return s->rwstate;
}

// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A48
void *X509_STORE_CTX_get_current_cert(const X509_STORE_CTX *ctx) {
    return ctx->current_cert;
}

// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A68
int SSL_state(const SSL *s) {
    return s->state;
}

// src: DMC3 src/lib/sdk/obj_001419B0.gcc.c func_00141A78
void *SSL_get_app_data_cb(const SSL *s) {
    return s->app_data_cb;
}
