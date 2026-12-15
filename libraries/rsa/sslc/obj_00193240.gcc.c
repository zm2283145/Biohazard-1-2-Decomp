// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_00193240.gcc.c */
/* NETHTTP.BIN: SSL-C's shutdown state of a connection.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193240.gcc.c. */

/* a connection, as far as these reach it */
typedef struct {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ int shutdown;
} SSL;

// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193328
void SSL_set_shutdown(SSL *s, int mode) {
    s->shutdown = mode;
}

// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193330
int SSL_get_shutdown(const SSL *s) {
    return s->shutdown;
}
