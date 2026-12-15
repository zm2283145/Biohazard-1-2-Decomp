// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB3A18.c */
/* netdnas: joins the given strings into one buffer and attaches it to the newest error. Adapted from SSLeay 0.9.0b,
   crypto/err/err.c (ERR_add_error_data). licence: ssleay (see THIRD_PARTY.md) */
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
#define func_00BB39C0 func_006E3E88 /* ERR_set_error_data */
#define func_00BC0A88 func_006F0A40 /* R_free */

#include "http/error_state.h"

extern char *func_006F09F0(int size);                                                    /* R_malloc */
extern void *func_006F0A18(void *block, unsigned int size, unsigned int previousSize);   /* R_realloc */
extern unsigned int strlen(const char *text);
extern char *strcat(char *destination, const char *source);

/* match: this compiler's variable arguments written out, as the file has no stdarg.h */
typedef char *va_list;
#define va_start(list, last) \
    ((list) = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg_pointer(list) (*(char **)(((list) += 8) - 8))
#define va_end(list) ((void)0)

/* likely: ERR_add_error_data (high; same instructions as nethttp's ERR_add_error_data; name held: already a symbol
   of the game) */
// src: PES6 src/overlays/https/func_00BB3A18.c func_00BB3A18
void func_006E3EE0(int count, ...) {
    va_list args;
    char *part, *next, *data;
    int i, used, capacity = 64;
    data = func_006F09F0(capacity + 1);
    if (!data) {
        return;
    }
    data[0] = '\0';
    va_start(args, count);
    used = 0;
    for (i = 0; i < count; i++) {
        part = va_arg_pointer(args);
        if (!part) {
            continue;
        }
        used += strlen(part);
        if (used > capacity) {
            next = func_006F0A18(data, used + 21, capacity + 1);
            capacity = used + 20;
            if (!next) {
                func_006F0A40(data);
                va_end(args);
                return;
            }
            data = next;
        }
        strcat(data, part);
    }
    func_006E3E88(data, ERR_TXT_MALLOCED | ERR_TXT_STRING);
    va_end(args);
}
