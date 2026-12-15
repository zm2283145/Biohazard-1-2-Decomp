// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > sceurl.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (sceurl.c). URL percent-encoding and decoding. */

/* the donor headers' and sources' names for these */
#define g_urlCharClass enlen
#include "http/scehttp_2.h"
#include "http/sceurl.h"

int url_encoded_len(const unsigned char *s);

extern char g_urlCharClass[256];

/* clang-format on */

/* Returns the length of s once percent-encoded. */
// src: OPENBN src/http/sceurl.c url_escaped_len
int url_encoded_len(const unsigned char *s) {
    int len = 0;

    if (*s != 0) {
        do {
            len += g_urlCharClass[*s];
            s++;
        } while (*s != 0);
    }
    return len;
}
