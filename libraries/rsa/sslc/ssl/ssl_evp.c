// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > ssl_evp.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_evp.c). SSL_EVP_PKEY_* and SSL_X509_certificate_type*: SSL-C
   wrappers of the EVP_PKEY_* functions. */

#include <stdio.h>
#include "ssl/ssl/ssl_locl_2.h"
#define SSL_EVP_GATED_TYPE 116

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_EVP_PKEY_bits
int SSL_EVP_PKEY_bits(EVP_PKEY *pkey) {
    if (pkey->type == SSL_EVP_GATED_TYPE) {
        if (SSL_feature_test(2) == 0) {
            goto zero;
        }
    }
    return EVP_PKEY_bits(pkey);
zero:
    return 0;
}

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_EVP_PKEY_missing_parameters
int SSL_EVP_PKEY_missing_parameters(EVP_PKEY *pkey) {
    if (SSL_feature_test(2) != 0) {
        return EVP_PKEY_missing_parameters(pkey);
    }
    return 0;
}

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_EVP_PKEY_key_type
int SSL_EVP_PKEY_key_type(int type) {
    return EVP_PKEY_key_type((EVP_PKEY *)type);
}

/* @bug: the export flag compares SSL_EVP_PKEY_size, which is bytes, with 512, so keys up to 4096 bits are marked
   export strength. SSLeay does the same. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_X509_certificate_type_ex
int SSL_X509_certificate_type_ex(sig_type, pkey)
int sig_type;
EVP_PKEY *pkey;
{
    int ret;

    ret = 0;
    if (pkey == NULL) {
        return (0);
    }

    switch (SSL_EVP_PKEY_key_type((int)pkey)) {
    case 6:
        ret = 0x11;
        ret |= 0x20;
        break;
    case 116:
        ret = 0x12;
        break;
    case 28:
        ret = 0x44;
        break;
    default:
        break;
    }

    switch (sig_type) {
    case 6:
        ret |= 0x100;
        break;
    case 512:
        ret |= 0x200;
        break;
    default:
        break;
    }

    if (SSL_EVP_PKEY_size(pkey) < 513) {
        ret |= 0x1000;
    }

    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_X509_certificate_type
int SSL_X509_certificate_type(x, pkey)
X509 *x;
EVP_PKEY *pkey;
{
    EVP_PKEY *pk;

    if (x == NULL) {
        return (0);
    }
    if (pkey == NULL) {
        pk = SSLCERT_get_pubkey(x);
    } else {
        pk = pkey;
    }
    if (pk == NULL) {
        return (0);
    }
    return (SSL_X509_certificate_type_ex(SSLCERT_get_signature_type(x), pk));
}
