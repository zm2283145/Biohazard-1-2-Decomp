// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > SSL_EVP_PKEY_free.c */
/* NETHTTP.BIN: SSL-C's SSL_EVP_PKEY_free, which only calls EVP_PKEY_free.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c. */

void EVP_PKEY_free(unsigned int pkey);

// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void SSL_EVP_PKEY_free(unsigned int pkey) {
    EVP_PKEY_free(pkey);
}
