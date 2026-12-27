// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > scehttpdate_weekday_long.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   weekday: the day number of a full weekday name, as RFC 850 dates write it. */

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

/* match: the names' tails stay in the game's data */


extern char D_0071A628[];



extern char D_0071A648[];

char D_0071A618[8] = "onday";

char D_0071A620[16] =
    "uesday\0\0"
    "hursday";

char D_0071A630[16] = "ednesday";

char D_0071A640[16] =
    "riday\0\0\0"
    "unday";

char D_0071A650[16] = "aturday";

/* Returns 0..6 for a full weekday name (RFC 850), -1 if none. */
// src: OPENBN src/http/scehttpdate.c http_parse_weekday_long
int weekday(const char *str, int len) {
    switch (str[0]) {
    case 'M':
        if (len != 6) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A618 /* "onday" */, 5) != 0) {
            goto bad;
        }
        return 1;
    case 'T':
        if (len == 7 && strncmp(str + 1, D_0071A620 /* "uesday" */, 6) == 0) {
            return 2;
        }
        if (len != 8) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A628 /* "hursday" */, 7) != 0) {
            goto bad;
        }
        return 4;
    case 'W':
        if (len != 9) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A630 /* "ednesday" */, 8) != 0) {
            goto bad;
        }
        return 3;
    case 'F':
        if (len != 6) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A640 /* "riday" */, 5) != 0) {
            goto bad;
        }
        return 5;
    case 'S':
        if (len == 6 && strncmp(str + 1, D_0071A648 /* "unday" */, 5) == 0) {
            return 0;
        }
        if (len != 8) {
            goto bad;
        }
        if (strncmp(str + 1, D_0071A650 /* "aturday" */, 7) != 0) {
            goto bad;
        }
        return 6;
    }
bad:
    return -1;
}
