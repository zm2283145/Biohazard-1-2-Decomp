// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > obj_0015A2E0.gcc_1.c */
/* NETHTTP.BIN: SSL-C: the RSA public-key decoding table, and the callback RSA verifies an octet string with.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015A2E0.gcc.c. */

extern int (*D_0071872C)();

char D_00718928[72] = {
    96, 16, 0, 0, 0, 0, 0, 0, 24, 0, 1, 0, 0, 0, 0, 0, 96, 2, 0, 0, 0, 0, 0, 0, 64, 66, 16, 16, 0, 0, 0, 0, 26, 0, 1,
    0, 0, 0, 0, 0, 96, 2, 0, 0, 0, 0, 0, 0, 64, 66, 16, 17, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,
};

// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A348
void *OP_rsa_pkcs1_public_key_decode(void) {
    return D_00718928;
}

// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A368
void RSA_set_ASN1_OCTET_verify_cb(int (*cb)()) {
    D_0071872C = cb;
}
