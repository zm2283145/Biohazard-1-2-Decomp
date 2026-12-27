// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BB36F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   ERR_remove_state: drops a thread's error ring (0 is the calling thread), and the table once it is empty. Derived
   from SSLeay / OpenSSL (notice below). */

/* Adapted from SSLeay 0.9.0b, crypto/err/err.c (ERR_remove_state).
 * licence: ssleay (see THIRD_PARTY.md) */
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

/* the shared headers below still use these donor placeholders */
#define func_00BAD1A0 get_common_global
#define func_00BB3280 ERR_STATE_free
#define func_00BC0748 R_lock_ctrl
#define func_00BC0850 R_thread_id
#include "http/error_state.h"
#include "http/ssleay_091b_types.h"
#include "http/locking.h"

extern char *lh_delete(LHASH *hash, char *key);

extern void lh_free(LHASH *hash);

char D_0071C1B0[48] =
    "./err/../err/err.c\0\0\0\0\0\0"
    "./err/../err/err.c";

// src: PES6 src/overlays/https/func_00BB36F0.c func_00BB36F0
void ERR_remove_state(unsigned long pid) {
    ErrorTables *tables = get_common_global();
    ERR_STATE key;
    ERR_STATE *removed;
    if (!tables->threadHash) {
        return;
    }
    if (pid == 0) {
        pid = R_thread_id();
    }
    key.pid = pid;
    R_lock_ctrl(CRYPTO_LOCK | CRYPTO_WRITE, CRYPTO_LOCK_ERR, D_0071C1B0 /* "./err/../err/err.c" */, 0x27c);
    removed = (ERR_STATE *)lh_delete(tables->threadHash, (char *)&key);
    if (!tables->threadHash->num_items) {
        lh_free(tables->threadHash);
        tables->threadHash = 0;
    }
    R_lock_ctrl(CRYPTO_UNLOCK | CRYPTO_WRITE, CRYPTO_LOCK_ERR, D_0071C1B0 /* "./err/../err/err.c" */, 0x28e);
    if (removed) {
        ERR_STATE_free(removed);
    }
}
