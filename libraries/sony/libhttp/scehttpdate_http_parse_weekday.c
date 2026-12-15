// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttpdate_http_parse_weekday.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpdate.c).
   wkday: the day number of an abbreviated weekday name. */

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"

/* clang-format on */

/* Returns 0..6 for an abbreviated weekday name (Sun = 0), -1 if none. */
// src: OPENBN src/http/scehttpdate.c http_parse_weekday
int wkday(const char *str) {
    switch (str[0]) {
    case 'M':
        if (str[1] != 'o') {
            goto bad;
        }
        if (str[2] != 'n') {
            goto bad;
        }
        return 1;
    case 'T':
        if (str[1] == 'u' && str[2] == 'e') {
            return 2;
        }
        if (str[1] != 'h') {
            goto bad;
        }
        if (str[2] != 'u') {
            goto bad;
        }
        return 4;
    case 'W':
        if (str[1] != 'e') {
            goto bad;
        }
        if (str[2] != 'd') {
            goto bad;
        }
        return 3;
    case 'F':
        if (str[1] != 'r') {
            goto bad;
        }
        if (str[2] != 'i') {
            goto bad;
        }
        return 5;
    case 'S':
        if (str[1] == 'u' && str[2] == 'n') {
            return 0;
        }
        if (str[1] != 'a') {
            goto bad;
        }
        if (str[2] != 't') {
            goto bad;
        }
        return 6;
    }
bad:
    return -1;
}
