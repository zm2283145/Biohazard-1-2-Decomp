// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_13.c */
/* NETHTTP.BIN: SSL-C's PK_METH_rsa_pkcs1: returns its table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

int rsa_padding_add_pkcs1_type_1();
int rsa_padding_add_pkcs1_type_2();
int rsa_padding_check_pkcs1_type_1();
int rsa_padding_check_pkcs1_type_2();
int pk_rsa_sslc_init();
int pk_rsa_sslc_cleanup();
int pk_unimplemented();
int pk_rsa_sslc();
int pk_rsa_get();

unsigned int D_00718568[4] = {
    (unsigned int)rsa_padding_add_pkcs1_type_1, (unsigned int)rsa_padding_check_pkcs1_type_1,
    (unsigned int)rsa_padding_add_pkcs1_type_2, (unsigned int)rsa_padding_check_pkcs1_type_2,
};

void *D_00718578[8] = {
    (void *)pk_rsa_sslc_init, (void *)pk_rsa_sslc_cleanup, (void *)pk_unimplemented, (void *)pk_rsa_sslc,
    (void *)pk_unimplemented, (void *)pk_unimplemented, (void *)pk_rsa_get, (void *)D_00718568,
};

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *PK_METH_rsa_pkcs1(void) {
    return D_00718578;
}
