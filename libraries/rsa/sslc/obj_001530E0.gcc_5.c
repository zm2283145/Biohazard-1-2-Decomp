// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_5.c */
/* NETHTTP.BIN: SSL-C's EVP_enc_null: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int null_init_key();
int null_cipher();

void *n_cipher[12] = {
    0, (void *)1, 0, 0, (void *)null_init_key, (void *)null_cipher, 0, 0, 0, 0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_enc_null(void) {
    return n_cipher;
}
