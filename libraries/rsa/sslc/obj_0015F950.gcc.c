// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_0015F950.gcc.c */
/* NETHTTP.BIN: SSL-C: where a certificate verification failed, and why.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sj/obj_0015F950.gcc.c. */

/* a certificate verification's state, as far as these reach it */
typedef struct {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ int error_depth;
    /* 0x24 */ int error;
} X509_STORE_CTX;

// src: DMC3 src/lib/cri/sj/obj_0015F950.gcc.c func_0015FC70
int X509_STORE_CTX_get_error_depth(const X509_STORE_CTX *ctx) {
    return ctx->error_depth;
}

// src: DMC3 src/lib/cri/sj/obj_0015F950.gcc.c func_0015FC78
int X509_STORE_CTX_get_error(const X509_STORE_CTX *ctx) {
    return ctx->error;
}
