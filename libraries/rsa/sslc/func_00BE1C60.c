// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BE1C60.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_CRL_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1C60.c. */

#include "http/m2c.h"
#include "nethttp/sslc/x509_obj.h"

M2C_UNK ASN1_STRING_free(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(void *);

M2C_UNK X509_ALGOR_free(s32);

M2C_UNK X509_CRL_INFO_free(s32);

extern char D_0071FA98[];

// src: PES6 src/overlays/https/func_00BE1C60.c func_00BE1C60
void X509_CRL_free(void *crl) {
    if (crl != NULL) {
        if (R_locked_add(crl + 0xC, -1, 6, ((void *)D_0071FA98), 0x115) <= 0) {
            X509_CRL_INFO_free(((SslcX509Crl *)crl)->crl);
            X509_ALGOR_free(((SslcX509Crl *)crl)->sig_alg);
            ASN1_STRING_free(((SslcX509Crl *)crl)->signature);
            R_free(crl);
        }
    }
}
