// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_8.c */
/* NETHTTP.BIN: SSL-C's EVP_md5: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int MD5_Final();
int MD5_Init();
int MD5_Update();
int RSA_sign();
int RSA_verify();

void *D_00716A98[18] = {
    (void *)0x4, (void *)0x8, (void *)0x10, (void *)MD5_Init, (void *)MD5_Update, (void *)MD5_Final,
    (void *)RSA_sign, (void *)RSA_verify, (void *)0x6, (void *)0x13, 0, 0,
    0, (void *)0x40, (void *)0x60, 0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_md5(void) {
    return D_00716A98;
}
