// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BC7DF8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl23_num_ciphers: the number of SSL 3 and SSL 2 ciphers together.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7DF8.c. */

extern int ssl2_num_ciphers(void);

extern int ssl3_num_ciphers(void);

// src: PES6 src/overlays/https/func_00BC7DF8.c func_00BC7DF8
int ssl23_num_ciphers() {
    return ssl3_num_ciphers() + ssl2_num_ciphers();
}
