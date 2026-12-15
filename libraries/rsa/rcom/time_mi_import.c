// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > time_mi_import.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi_import.c). time_mi_import: the inverse of
   time_mi_export: reads a UTCTime (kind 1), a GeneralizedTime (2), "YYYY:MM:DD:hh:mm:ss" (6) or raw big-endian seconds
   (3) into the time of the scratch. The fields are read with a template of ten {value, width, separator} records. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#include <ctype.h>
#include <stdio.h>
#include "ssl/crypto/bn/bn_2.h"
#include "rcom/time_mi_2.h"

typedef struct {
    long value;
    long width;
    char sep;
} R_TimeField;

long str_to_ints();

/* Reads at most maxf numeric fields from s: each may start with a separator (which must be the one
 * the field prescribes, if any) and has up to `width` decimal digits. Returns the number of fields
 * read. */
// src: OPENBN ref/rcom-1.1.0/time_mi_import.c time_mi_scan
long str_to_ints(s, len, f, maxf)
char *s;
long len;
R_TimeField *f;
long maxf;
{
    long i;
    long pos;
    long n;
    char c;

    i = pos = 0;
    for (; i < maxf; i++) {
        if (pos >= len) {
            break;
        }
        if ((c = s[pos++]) == 0) {
            break;
        }
        if (!isdigit(c)) {
            if (f[i].sep != 0 && f[i].sep != c) {
                goto done;
            } else {
                f[i].sep = c;
                f[i].value = 0;
                n = 0;
            }
        } else {
            f[i].value = c - '0';
            n = 1;
        }
        while (n < f[i].width) {
            if (pos >= len || (c = s[pos++]) == 0 || !isdigit(c)) {
                goto done;
            }
            f[i].value = f[i].value * 10;
            f[i].value = f[i].value + (c - '0');
            n++;
        }
    }
done:
    return i;
}
