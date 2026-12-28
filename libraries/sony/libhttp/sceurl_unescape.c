// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > sceurl_unescape.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). URL percent-encoding and decoding. */

/* the donor headers' and sources' names for these */
#define g_urlCharClass enlen
#include "http/scehttp_2.h"
#include "http/sceurl.h"

extern char g_urlCharClass[256];

/* the donor's static `hex`, a pointer to "0123456789ABCDEF" that stays in the game's data */

int url_encoded_len(const unsigned char *s);

char D_0071A340[32] = "0123456789ABCDEF";

const char *D_00715100 = (const char *)D_0071A340;

static __inline__ int url_ishex(int c) {
    int ok = 0;

    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
        ok = 1;
    }
    return ok;
}

/* Returns the decoded length of s, or -1 if a %XX sequence is incomplete or
 * a byte is not allowed unescaped. */
// src: OPENBN src/http/sceurl.c url_unescape_len
int url_decoded_len(const unsigned char *s) {
    int len = 0;

    while (*s != 0) {
        if (*s == '%') {
            if (s[1] == 0 || !url_ishex(s[1]) || s[2] == 0 || !url_ishex(s[2])) {
                return -1;
            }
            len += 3;
        } else {
            len++;
            if (*s != '+' && g_urlCharClass[*s] != 1) {
                return -1;
            }
        }
        s++;
    }
    return len;
}

static __inline__ int url_hexval(unsigned char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

/* Decodes the %XX sequences of s into a new buffer. Returns 0 if an escape
 * is malformed or allocation fails. */
// src: OPENBN src/http/sceurl.c sceURLUnescape
char *sceURLUnescape(const char *escaped) {
    const unsigned char *str = (const unsigned char *)escaped;
    int len;
    char *out;
    char *dst;
    unsigned char c;

    len = url_decoded_len(str);
    if (len < 0) {
        return 0;
    }

    out = xmalloc(len + 1);
    if (out == 0) {
        return 0;
    }

    dst = out;
    c = *str;
    if (c != 0) {
        do {
            if (c == '%') {
                *dst = (char)((url_hexval(str[1]) << 4) + url_hexval(str[2]));
                dst++;
                str += 3;
            } else {
                *dst++ = *str++;
            }
            c = *str;
        } while (c != 0);
    }
    *dst = 0;

    return out;
}

// src: OPENBN src/http/sceurl.c sceURLEscape
char *sceURLEscape(const char *str) {
    const unsigned char *s = (const unsigned char *)str;
    int len = url_encoded_len(s);
    char *buf = xmalloc(len + 1);
    char *out;

    if (!buf) {
        return 0;
    }
    out = buf;
    if (*s != 0) {
        do {
            if (g_urlCharClass[*s] == 3) {
                *out = '%';
                out[1] = D_00715100[*s >> 4];
                out[2] = D_00715100[*s & 0xF];
                out += 3;
            } else {
                *out = *s;
                out += 1;
            }
            s++;
        } while (*s != 0);
    }
    *out = 0;
    return buf;
}
