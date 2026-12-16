// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_7.c */
/* NETHTTP.BIN: SSL-C's EVP_md2: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int MD2_Final();
int MD2_Init();
int MD2_Update();
int RSA_sign();
int RSA_verify();

void *D_00716A50[18] = {
    (void *)0x3, (void *)0x7, (void *)0x10, (void *)MD2_Init, (void *)MD2_Update, (void *)MD2_Final,
    (void *)RSA_sign, (void *)RSA_verify, (void *)0x6, (void *)0x13, 0, 0,
    0, (void *)0x10, (void *)0x98, 0, 0, 0,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_md2(void) {
    return D_00716A50;
}
