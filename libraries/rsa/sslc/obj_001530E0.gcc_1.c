// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_1.c */
/* NETHTTP.BIN: SSL-C's EVP_des_cbc: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int des_cbc_init_key();
int des_cbc_cipher();

void *d_cbc_cipher[12] = {
    (void *)31, (void *)8, (void *)8, (void *)8, (void *)des_cbc_init_key, (void *)des_cbc_cipher, 0, (void *)384, 0,
    0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_des_cbc(void) {
    return d_cbc_cipher;
}
