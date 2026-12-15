// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > SSL_EVP_PKEY_new.c */
/* NETHTTP.BIN: SSL-C's SSL_EVP_PKEY_* names for EVP_PKEY's functions: each only calls the other.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c. */

void *EVP_PKEY_new(const char *arg);
void EVP_PKEY_reference_inc(unsigned int pkey);
int EVP_PKEY_assign(void);

/* match: the arguments pass through untouched; the types are the donor's, which give these bytes */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int SSL_EVP_PKEY_new(const char *arg) {
    return (int)EVP_PKEY_new(arg);
}

// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void SSL_EVP_PKEY_reference_inc(unsigned int pkey) {
    EVP_PKEY_reference_inc(pkey);
}

// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int SSL_EVP_PKEY_assign(void) {
    return EVP_PKEY_assign();
}
