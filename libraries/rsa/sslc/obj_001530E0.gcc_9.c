// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_9.c */
/* NETHTTP.BIN: SSL-C's EVP_md5_digest: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int MD5_Final();
int MD5_Init();
int MD5_Update();

void *D_00716AE0[18] = {
    (void *)0x4, 0, (void *)0x10, (void *)MD5_Init, (void *)MD5_Update, (void *)MD5_Final,
    0, 0, 0, 0, 0, 0,
    0, (void *)0x40, (void *)0x60, 0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_md5_digest(void) {
    return D_00716AE0;
}
