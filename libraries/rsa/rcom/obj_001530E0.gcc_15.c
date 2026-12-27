// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > obj_001530E0.gcc_15.c */
/* NETHTTP.BIN: SSL-C's OP_rsa_pkcs1_public_key_encode: returns its table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

char D_00718970[48] = {
    50, 0, 16, 0, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 0, 49, 16, 16, 0, 0, 0, 0, 0, 49, 16, 17, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *OP_rsa_pkcs1_public_key_encode(void) {
    return D_00718970;
}
