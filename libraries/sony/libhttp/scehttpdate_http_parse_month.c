// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttpdate_http_parse_month.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c). HTTP dates: parsing of the RFC 1123, RFC 850 and asctime
   formats into seconds since the epoch, and formatting as RFC 1123. */

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

/* Returns 1..12 for an abbreviated month name, -1 if none. */
// src: OPENBN src/http/scehttpdate.c http_parse_month
int month3(const char *str) {
    switch (str[0]) {
    case 'J':
        if (str[1] == 'a' && str[2] == 'n') {
            return 1;
        }
        if (str[1] != 'u') {
            goto bad;
        }
        if (str[2] == 'n') {
            return 6;
        }
        if (str[2] != 'l') {
            goto bad;
        }
        return 7;
    case 'F':
        if (str[1] != 'e') {
            goto bad;
        }
        if (str[2] != 'b') {
            goto bad;
        }
        return 2;
    case 'M':
        if (str[1] != 'a') {
            goto bad;
        }
        if (str[2] == 'r') {
            return 3;
        }
        if (str[2] != 'y') {
            goto bad;
        }
        return 5;
    case 'A':
        if (str[1] == 'p' && str[2] == 'r') {
            return 4;
        }
        if (str[1] != 'u') {
            goto bad;
        }
        if (str[2] != 'g') {
            goto bad;
        }
        return 8;
    case 'S':
        if (str[1] != 'e') {
            goto bad;
        }
        if (str[2] != 'p') {
            goto bad;
        }
        return 9;
    case 'O':
        if (str[1] != 'c') {
            goto bad;
        }
        if (str[2] != 't') {
            goto bad;
        }
        return 10;
    case 'N':
        if (str[1] != 'o') {
            goto bad;
        }
        if (str[2] != 'v') {
            goto bad;
        }
        return 11;
    case 'D':
        if (str[1] != 'e') {
            goto bad;
        }
        if (str[2] != 'c') {
            goto bad;
        }
        return 12;
    }
bad:
    return -1;
}
