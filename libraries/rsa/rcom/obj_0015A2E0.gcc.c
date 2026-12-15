// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > obj_0015A2E0.gcc.c */
/* NETHTTP.BIN: SSL-C: the RSA private-key decoding table, and the callback RSA verifies with.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015A2E0.gcc.c. */

extern char D_00718730[];
extern int (*D_00718728)();

// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A348
void *OP_rsa_pkcs1_private_key_decode(void) {
    return D_00718730;
}

// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A368
void RSA_set_verify_cb(int (*cb)()) {
    D_00718728 = cb;
}
