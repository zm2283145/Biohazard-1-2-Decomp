// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_4.c */
/* NETHTTP.BIN: SSL-C's EVP_rc2_40_cbc: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

extern char r2_40_cbc_cipher[];

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_rc2_40_cbc(void) {
    return r2_40_cbc_cipher;
}
