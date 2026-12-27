// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_11.c */
/* NETHTTP.BIN: SSL-C's EVP_sha1: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int SHA1_Init();
int SHA1_Update();
int SHA1_Final();
int RSA_sign();
int RSA_verify();
int SHA1_Setup();

char D_0071C208[56] =
    "MD2 part of RCOM 1.1.0 06-Mar-2001\0\0\0\0\0\0"
    "md2(char)";

void *D_00716B70[20] = {
    (void *)64, (void *)65, (void *)20, (void *)SHA1_Init, (void *)SHA1_Update, (void *)SHA1_Final, (void *)RSA_sign,
    (void *)RSA_verify, (void *)6, (void *)19, 0, 0, 0, (void *)64, (void *)196, (void *)SHA1_Setup, 0, 0,
    (void *)D_0071C208, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_sha1(void) {
    return D_00716B70;
}
