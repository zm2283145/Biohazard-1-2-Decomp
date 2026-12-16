// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_10.c */
/* NETHTTP.BIN: SSL-C's EVP_sha1_digest: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int SHA1_Final();
int SHA1_Init();
int SHA1_Setup();
int SHA1_Update();

void *D_00716B28[18] = {
    (void *)0x40, (void *)0x41, (void *)0x14, (void *)SHA1_Init, (void *)SHA1_Update, (void *)SHA1_Final,
    0, 0, 0, 0, 0, 0,
    0, (void *)0x40, (void *)0xC4, (void *)SHA1_Setup, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_sha1_digest(void) {
    return D_00716B28;
}
