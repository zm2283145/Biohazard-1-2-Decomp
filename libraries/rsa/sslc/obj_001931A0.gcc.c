// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001931A0.gcc.c */
/* NETHTTP.BIN: SSL-C's BIO callback and its argument.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001931A0.gcc.c. */

/* a BIO, as far as these reach it */
typedef struct {
    /* 0x00 */ void *method;
    /* 0x04 */ long (*callback)();
    /* 0x08 */ char *cb_arg;
} BIO;

// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931A0
void BIO_set_cb(BIO *bio, long (*cb)()) {
    bio->callback = cb;
}

// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931A8
void *BIO_get_cb(BIO *bio) {
    return bio->callback;
}

// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931B0
void BIO_set_cb_arg(BIO *bio, char *arg) {
    bio->cb_arg = arg;
}

// src: DMC3 src/lib/cri/misc/obj_001931A0.gcc.c func_001931B8
char *BIO_get_cb_arg(BIO *bio) {
    return bio->cb_arg;
}
