// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > ssl > t1_lib.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (t1_lib.c).
   Small functions of the TLS 1 method: session timeout, the base method and freeing a connection. */

/* ssl/t1_lib.c */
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
#include <stdio.h>
#include "ssl/crypto/objects/objects_2.h"
#include "ssl/ssl/ssl_locl_2.h"
#ifndef NO_PROTO

long tls1_default_timeout(void);

#else

long tls1_default_timeout();

#endif

extern SSL_METHOD TLSv1_data;

int tls1_alert_code();
int tls1_cert_verify_mac();
int tls1_change_cipher_state();
int tls1_enc();
int tls1_final_finish_mac();
int tls1_generate_master_secret();
int tls1_mac();
int tls1_setup_key_block();

unsigned int D_007199C8[22] = {
    (unsigned int)tls1_enc, (unsigned int)tls1_mac, (unsigned int)tls1_setup_key_block,
    (unsigned int)tls1_generate_master_secret, (unsigned int)tls1_change_cipher_state,
    (unsigned int)tls1_final_finish_mac, 0x0000000CU, (unsigned int)tls1_cert_verify_mac, 0x65696C63U,
    0x6620746EU, 0x73696E69U, 0x00646568U, 0x00000000U, 0x0000000FU, 0x76726573U, 0x66207265U, 0x73696E69U,
    0x00646568U, 0x00000000U, 0x0000000FU, (unsigned int)tls1_alert_code, 0x00000000U,
};

// src: OPENBN ref/sslc-2.1.0/ssl/t1_lib.c tls1_default_timeout
long tls1_default_timeout() {
    /* 2 hours, the 24 hours mentioned in the TLSv1 spec
     * is way too long for http, the cache would over fill */
    return (60 * 60 * 2);
}

// src: OPENBN ref/sslc-2.1.0/ssl/t1_lib.c tlsv1_base_method
SSL_METHOD *tlsv1_base_method() {
    return (&TLSv1_data);
}

// src: OPENBN ref/sslc-2.1.0/ssl/t1_lib.c tls1_free
void tls1_free(s) SSL *s;
{
    ssl3_free(s);
}

#if 0
#endif

#ifdef VERSION_F2
unsigned int __tbl_TLSv1_data_f2[24] __asm__("TLSv1_data") __attribute__((section(".data.TLSv1_data"))) = {
    0x00000301U, (unsigned int)&tls1_new, (unsigned int)&tls1_clear, (unsigned int)&tls1_free, (unsigned int)&ssl_undefined_function, (unsigned int)&ssl_undefined_function,
    (unsigned int)&ssl3_read, (unsigned int)&ssl3_peek, (unsigned int)&ssl3_write, (unsigned int)&ssl3_shutdown, (unsigned int)&ssl3_renegotiate, (unsigned int)&ssl3_renegotiate_check,
    (unsigned int)&ssl3_ctrl, (unsigned int)&ssl3_ctx_ctrl, (unsigned int)&ssl3_get_cipher_by_char, (unsigned int)&ssl3_put_cipher_by_char, (unsigned int)&ssl3_pending, (unsigned int)&ssl3_num_ciphers,
    (unsigned int)&ssl3_get_cipher, (unsigned int)&ssl_bad_method, (unsigned int)&tls1_default_timeout, (unsigned int)&D_007199C8, 0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_TLSv1_data_f1[24] __asm__("TLSv1_data") __attribute__((section(".data.TLSv1_data"))) = {
    0x00000301U, (unsigned int)&tls1_new, (unsigned int)&tls1_clear, (unsigned int)&tls1_free, (unsigned int)&ssl_undefined_function, (unsigned int)&ssl_undefined_function,
    (unsigned int)&ssl3_read, (unsigned int)&ssl3_peek, (unsigned int)&ssl3_write, (unsigned int)&ssl3_shutdown, (unsigned int)&ssl3_renegotiate, (unsigned int)&ssl3_renegotiate_check,
    (unsigned int)&ssl3_ctrl, (unsigned int)&ssl3_ctx_ctrl, (unsigned int)&ssl3_get_cipher_by_char, (unsigned int)&ssl3_put_cipher_by_char, (unsigned int)&ssl3_pending, (unsigned int)&ssl3_num_ciphers,
    (unsigned int)&ssl3_get_cipher, (unsigned int)&ssl_bad_method, (unsigned int)&tls1_default_timeout, (unsigned int)&D_007199C8, 0x00000000U, 0x00000000U,
};
#endif
