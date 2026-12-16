// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_6.c */
/* NETHTTP.BIN: SSL-C's EVP_dss1: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int DSA_sign();
int DSA_verify();
int SHA1_Final();
int SHA1_Init();
int SHA1_Update();

void *D_00716A08[18] = {
    (void *)0x74, (void *)0x71, (void *)0x14, (void *)SHA1_Init, (void *)SHA1_Update, (void *)SHA1_Final,
    (void *)DSA_sign, (void *)DSA_verify, (void *)0x74, (void *)0x42, (void *)0x71, (void *)0x46,
    0, (void *)0x40, (void *)0xC4, 0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_dss1(void) {
    return D_00716A08;
}
