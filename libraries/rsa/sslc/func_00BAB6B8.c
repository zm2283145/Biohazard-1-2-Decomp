// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAB6B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   sslcert_do_d2i_PublicKey: decodes a DER public key info record into an EVP key, replacing *out and holding a
   second reference for it. The type argument is not used.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB6B8.c. */

#include "http/rcom_certificate.h"

extern X509_PUBKEY *d2i_X509_PUBKEY(X509_PUBKEY **key, u8 **input, long length);

extern EVP_PKEY *X509_PUBKEY_get(X509_PUBKEY *key);

extern void SSLCERT_PKEY_free(EVP_PKEY *key);

extern void SSLCERT_PKEY_reference_inc(EVP_PKEY *key);

extern void X509_PUBKEY_free(X509_PUBKEY *key);

// src: PES6 src/overlays/https/func_00BAB6B8.c func_00BAB6B8
EVP_PKEY *sslcert_do_d2i_PublicKey(s32 type, EVP_PKEY **out, u8 **input, long length) {
    X509_PUBKEY *encoded;
    EVP_PKEY *key;
    encoded = d2i_X509_PUBKEY(0, input, length);
    if (!encoded) {
        return 0;
    }
    key = X509_PUBKEY_get(encoded);
    if (out && key) {
        if (*out) {
            SSLCERT_PKEY_free(*out);
        }
        *out = key;
        SSLCERT_PKEY_reference_inc(key);
    }
    X509_PUBKEY_free(encoded);
    return key;
}
