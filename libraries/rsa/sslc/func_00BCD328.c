// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BCD328.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_get_ex_data_X509_STORE_CTX_idx: the extra-data index under which the verify callback finds its SSL, registered
   on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD328.c. */

char D_0071DF20[48] =
    "SSL for verify callback\0"
    "./ssl/../ssl/ssl_cert.c";

// src: PES6 src/overlays/https/func_00BCD328.c func_00BCD328
int SSL_get_ex_data_X509_STORE_CTX_idx() {
    /* ssl_x509_store_ctx_idx is initialized to -1. */
    extern int D_00719268;
    if (D_00719268 < 0) {
        D_00719268 = SSLCERT_STORE_CTX_get_ex_new_index(0, D_0071DF20 /* "SSL for verify callback" */, (void *)0,
                                                        (void *)0, (void *)0);
    }
    return D_00719268;
}

char D_00719268[8] = "\377\377\377\377";
