// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto > rc2 > rc2_skey_bn.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rc2_skey_bn.c).
   RC2_set_key: expands a key to 64 words with the effective key bits. */

/* crypto/rc2/rc2_skey.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 *
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 *
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */

/* the donor headers' and sources' names for these */
#define key_table D_0071D670
#define rc2_default_key D_00720738
#include "nethttp/sslc-2.1.0/crypto/rc2/rc2.h"
#include "ssl/crypto/rc2/rc2_locl.h"

extern const unsigned char key_table[256];

extern unsigned char rc2_default_key[1];

/* @bug: bits above 1024 are not capped, which indexes before the buffer, and a length of 0 reads the byte before it.
   SSLeay caps the bits. */
// src: OPENBN ref/sslc-2.1.0/crypto/rc2/rc2_skey_bn.c RC2_set_key
void RC2_set_key(key, len, data, bits) RC2_KEY *key;
int len;
unsigned char *data;
int bits;
{
    unsigned char k[128];
    int i;
    int nbits;
    int j;
    int c;

    if (len < 0) {
        len = 1;
        data = rc2_default_key;
    } else if (len > 128) {
        len = 128;
    }
    if (bits == 0) {
        bits = 1024;
    }

    nbits = bits;
    j = (nbits + 7) / 8;
    c = ~(255 << (nbits + 8 - j * 8));

    memcpy(k, data, len);

    for (i = len; i < 128; i++) {
        k[i] = key_table[(k[i - 1] + k[i - len]) & 0xff];
    }

    k[128 - j] = key_table[k[128 - j] & c];

    for (i = 127 - j; i >= 0; i--) {
        k[i] = key_table[(k[i + 1] ^ k[i + j]) & 0xff];
    }

    for (i = 0; i < 128; i += 2) {
        key->data[i / 2] = k[i] | (k[i + 1] << 8);
    }
}
