/* BOTH GAMES | online > connection > ipstr.c */
/* Dotted IPv4 address text to a number. */
#include "common.h"

s32 atoi();
u32 strlen();

/* "a.b.c.d" with one to three digits in each part: a | b << 8 | c << 16 | d << 24, or 0 for anything else.
   match: the first octet is a u16 local (a u32 puts two of the octets in the other pair of temporaries).
   Both games. */
u32 parse_ipv4_string(char *s) {
    s32 dots = 0;
    s32 digits = 0;
    char *p;
    u32 i;
    u16 a;
    u32 b;
    u32 c;
    u32 d;

    p = s;
    while (*p != 0) {
        if (*p >= '0' && *p <= '9') {
            digits++;
            if (digits == 4) {
                return 0;
            }
        } else if (*p == '.') {
            dots++;
            digits = 0;
            if (dots == 4) {
                return 0;
            }
            p++;
            continue;
        } else {
            return 0;
        }
        p++;
    }
    i = 0;
    a = atoi(s) & 0xFF;
    while (i < strlen(s) && s[i] != '.') {
        i++;
    }
    if (i < strlen(s)) {
        i++;
    }
    b = atoi(s + i) & 0xFF;
    while (i < strlen(s) && s[i] != '.') {
        i++;
    }
    if (i < strlen(s)) {
        i++;
    }
    c = atoi(s + i) & 0xFF;
    while (i < strlen(s) && s[i] != '.') {
        i++;
    }
    if (i < strlen(s)) {
        i++;
    }
    d = atoi(s + i) & 0xFF;
    return (((d & 0xFF) << 24) & 0xFF000000) | ((((c & 0xFF) << 16) & 0xFF0000) | ((a & 0xFF) | (((b & 0xFF) << 8) & 0xFF00)));
}
