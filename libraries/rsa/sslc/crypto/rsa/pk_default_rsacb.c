// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > pk_default_rsacb.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (pk_default_rsacb.c).
   RSA_sign_ASN1_OCTET_STRING and its verify, through the installed callbacks; 0 without one. */

/* the donor headers' and sources' names for these */
#define rsa_asn1_octet_sign_hook D_00718724
#define rsa_asn1_octet_verify_hook D_0071872C
#include <stdio.h>
#include "ssl/crypto/rsa/rsa_2.h"

extern void *rsa_asn1_octet_sign_hook;

extern void *rsa_asn1_octet_verify_hook;

/* default hooks: generic function pointers, cast by the callers. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_rsacb.c RSA_sign_ASN1_OCTET_STRING
int RSA_sign_ASN1_OCTET_STRING(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret,
                               unsigned int *siglen, RSA *rsa) {
    int ret = 0;

    if (rsa_asn1_octet_sign_hook != 0) {
        ret = (*(int (*)(int, unsigned char *, unsigned int, unsigned char *, unsigned int *,
                         void *))rsa_asn1_octet_sign_hook)(type, m, m_len, sigret, siglen, rsa);
    }
    return ret;
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_rsacb.c RSA_verify_ASN1_OCTET_STRING
int RSA_verify_ASN1_OCTET_STRING(int type, unsigned char *m, unsigned int m_len, unsigned char *sigbuf,
                                 unsigned int siglen, RSA *rsa) {
    int ret = 0;

    if (rsa_asn1_octet_verify_hook != 0) {
        ret = (*(int (*)(int, unsigned char *, unsigned int, unsigned char *, unsigned int,
                         void *))rsa_asn1_octet_verify_hook)(type, m, m_len, sigbuf, siglen, rsa);
    }
    return ret;
}
