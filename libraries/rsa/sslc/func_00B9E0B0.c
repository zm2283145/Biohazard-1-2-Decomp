// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9E0B0.c */
/* NETHTTP.BIN: library code: a2d_ASN1_OBJECT.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E0B0.c. */

#include "nethttp/sslc/err.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern size_t strlen_call(const char *);

// src: PES6 src/overlays/https/func_00B9E0B0.c func_00B9E0B0
int a2d_ASN1_OBJECT(unsigned char *out, int olen, char *buf, int num) {
    int i;
    int first;
    int len = 0;
    int c;
    char tmp[24];
    char *p;
    unsigned long l;
    if (num == 0) {
        return 0;
    } else if (num == (-1)) {
        num = strlen_call(buf);
    }
    p = buf;
    c = *(p++);
    num--;
    if ((c >= '0') && (c <= '2')) {
        first = (c - '0') * 40;
    } else {
        ERR_put_error(13, 100, 119, (void *)0, 0);
        goto err;
    }
    if (num <= 0) {
        ERR_put_error(13, 100, 126, (void *)0, 0);
        goto err;
    }
    c = *(p++);
    num--;
    for (;;) {
        if (num <= 0) {
            break;
        }
        if ((c != '.') && (c != ' ')) {
            ERR_put_error(13, 100, 122, (void *)0, 0);
            goto err;
        }
        l = 0;
        for (;;) {
            if (num <= 0) {
                break;
            }
            num--;
            c = *(p++);
            if ((c == ' ') || (c == '.')) {
                break;
            }
            if ((c < '0') || (c > '9')) {
                ERR_put_error(13, 100, 121, (void *)0, 0);
                goto err;
            }
            l = (l * 10L) + ((long)(c - '0'));
        }

        if (len == 0) {
            if ((first < 2) && (l >= 40)) {
                ERR_put_error(13, 100, 132, (void *)0, 0);
                goto err;
            }
            l += (long)first;
        }
        i = 0;
        for (;;) {
            tmp[i++] = ((unsigned char)l) & 0x7f;
            l >>= 7L;
            if (l == 0L) {
                break;
            }
        }

        if (out != ((void *)0)) {
            if ((len + i) > olen) {
                ERR_put_error(13, 100, 16, (void *)0, 0);
                goto err;
            }
            while ((--i) > 0) {
                out[len++] = tmp[i] | 0x80;
            }

            out[len++] = tmp[0];
        } else {
            len += i;
        }
    }

    return len;
err:
    return 0;
}
