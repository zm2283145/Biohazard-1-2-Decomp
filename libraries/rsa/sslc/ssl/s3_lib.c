// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_lib.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_lib.c).
   Small functions of the SSL 3 method: session timeout, the base method and the cipher count. */

/* ssl/s3_lib.c */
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
#define SSLv3_data D_00719208
#include <stdio.h>
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/ssl/ssl_locl_2.h"
#define SSL3_NUM_CIPHERS    (sizeof(ssl3_ciphers)/sizeof(SSL_CIPHER))
#ifndef NOPROTO

long ssl3_default_timeout(void);

#else

long ssl3_default_timeout();

#endif

extern SSL_CIPHER ssl3_ciphers[35];

extern SSL_METHOD SSLv3_data;

unsigned int D_007191B0[22] = {
    (unsigned int)ssl3_enc, (unsigned int)ssl3_mac, (unsigned int)ssl3_setup_key_block,
    (unsigned int)ssl3_generate_master_secret, (unsigned int)ssl3_change_cipher_state,
    (unsigned int)ssl3_final_finish_mac, 0x00000024U, (unsigned int)ssl3_cert_verify_mac, 0x544E4C43U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000004U, 0x52565253U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000004U, (unsigned int)ssl3_alert_code, 0x00000000U,
};

SSL_METHOD D_00719208 = {
    768, ssl3_new, ssl3_clear, ssl3_free, ssl_undefined_function, ssl_undefined_function, ssl3_read, ssl3_peek,
    ssl3_write, ssl3_shutdown, ssl3_renegotiate, ssl3_renegotiate_check, ssl3_ctrl, ssl3_ctx_ctrl,
    ssl3_get_cipher_by_char, ssl3_put_cipher_by_char, ssl3_pending, ssl3_num_ciphers, ssl3_get_cipher,
    (struct ssl_method_st *(*)())ssl_bad_method, ssl3_default_timeout, (struct ssl3_enc_method *)D_007191B0, 0,
};

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_default_timeout
long ssl3_default_timeout() {
    /* 2 hours, the 24 hours mentioned in the SSLv3 spec
     * is way too long for http, the cache would over fill */
    return (60 * 60 * 2);
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c sslv3_base_method
SSL_METHOD *sslv3_base_method() {
    return (&SSLv3_data);
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_lib.c ssl3_num_ciphers
int ssl3_num_ciphers() {
    return (SSL3_NUM_CIPHERS);
}

#line 467 /* the line number is part of the binary */
#line 683 /* the line number is part of the binary */
#line 729 /* the line number is part of the binary */
