// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > func_00B9EE98.c */
/* netdnas: writes a time into an ASN.1 UTCTime string, through the installed time encoder. */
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

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BC1448 func_006F1400

#include "ssl/netdnas_sslc.h"
#include "http/time_callbacks.h"

enum { UTC_TIME_TYPE = 23, UTC_BUFFER_SIZE = 17, UTC_ENCODE_LENGTH = 14 };
extern u32 strlen(const char *text);

/* likely: ASN1_UTCTIME_set (high; same instructions as nethttp's ASN1_UTCTIME_set; name held: already a symbol of
   the game) */
// src: PES6 src/overlays/https/func_00B9EE98.c func_00B9EE98
ASN1_STRING *func_006CF830(ASN1_STRING *value, const HttpsTime *time) {
    if (!time) {
        return 0;
    }
    if (!value) {
        value = func_006CFFC0(UTC_TIME_TYPE);
        if (!value) {
            return 0;
        }
    }
    if (!value->data || (u32)value->length < UTC_BUFFER_SIZE) {
        if (value->data) {
            func_006F0A40(value->data);
        }
        value->data = func_006F09F0(UTC_BUFFER_SIZE);
        if (!value->data) {
            return 0;
        }
    }
    if (!func_006F1400(time, 1, value->data, UTC_ENCODE_LENGTH)) {
        value->type = UTC_TIME_TYPE;
        value->length = strlen((const char *)value->data);
        return value;
    }
    func_006E3848(13, 224, 123, 0, 0);
    return 0;
}
