// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > evp > p_lib.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (p_lib.c).
   Key accessors that are macros in SSLeay: adding a reference, the key's base type, the size of its first RSA value
   and its saved type. */
/* crypto/evp/p_lib.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/crypto/evp/evp_2.h"
#include "ssl/crypto/asn1/asn1_mac_2.h"
#include "ssl/crypto/x509/x509_2.h"

#ifndef NOPROTO
void EVP_PKEY_free_it(EVP_PKEY *x);
#else
void EVP_PKEY_free_it();
#endif

/* SSL-C: accessors, as in evp_lib.c. */
extern char D_0071D260[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0071D260
/* EVPerr(EVP_F_D2I_PKEY,EVP_R_UNSUPPORTED_CIPHER); */
/* EVPerr(EVP_F_D2I_PKEY,EVP_R_IV_TOO_LARGE); */
// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_reference_inc
void EVP_PKEY_reference_inc(pkey) EVP_PKEY *pkey;
{
#line 174 /* the line number is part of the binary */
    CRYPTO_add(&pkey->references, 1, CRYPTO_LOCK_EVP_PKEY);
}

// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_key_type
int EVP_PKEY_key_type(pkey)
EVP_PKEY *pkey;
{
    return (EVP_PKEY_type(pkey->type));
}

// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_get_num_primes
int EVP_PKEY_get_num_primes(pkey)
EVP_PKEY *pkey;
{
    int num;

    if (EVP_PKEY_type(pkey->type) != EVP_PKEY_RSA) {
        return (0);
    }
    RSA_get(pkey->pkey.rsa, 1, NULL, &num);
    return (num);
}

// src: OPENBN ref/sslc-2.1.0/crypto/evp/p_lib.c EVP_PKEY_save_type
int EVP_PKEY_save_type(pkey)
EVP_PKEY *pkey;
{
    return (pkey->save_type);
}

void EVP_PKEY_free_it();

#ifdef VERSION_F2
unsigned int __tbl_D_0071D260_f2_0[6] __asm__("D_0071D260") __attribute__((section(".data.D_0071D260"))) = {
    0x76652F2EU, 0x2E2E2F70U, 0x7076652FU, 0x6C5F702FU, 0x632E6269U, 0x00000000U,
};
#else
unsigned int __tbl_D_0071D260_f1_0[6] __asm__("D_0071D260") __attribute__((section(".data.D_0071D260"))) = {
    0x76652F2EU, 0x2E2E2F70U, 0x7076652FU, 0x6C5F702FU, 0x632E6269U, 0x00000000U,
};
#endif
