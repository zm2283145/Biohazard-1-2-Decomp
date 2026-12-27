// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc.c */
/* NETHTTP.BIN: SSL-C's EVP_des_ede3_cbc: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int des_cbc_ede3_init_key();
int des_cbc_ede_cipher();

void *D_007167B8[12] = {
    (void *)44, (void *)8, (void *)24, (void *)8, (void *)des_cbc_ede3_init_key, (void *)des_cbc_ede_cipher, 0,
    (void *)1152, 0, 0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_des_ede3_cbc(void) {
    return D_007167B8;
}
