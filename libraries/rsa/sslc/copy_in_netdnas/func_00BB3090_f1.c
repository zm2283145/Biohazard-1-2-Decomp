// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB3090_f1.c */
/* netdnas (File 1): decodes one block of base64 text, skipping leading white space and trailing line ends. Returns the
   number of bytes written (three for every four characters, padding included), or -1 for bad input. RCOM 1.1.0, the
   crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3090.c. */
#include "ssl/netdnas_sslc.h"

/* class of each 7-bit character, as in func_006E3330: 0xE0 is white space, (value | 0x13) == 0xF3 is not data */
extern unsigned char D_00756058[128];

/* @bug: the first character is read even when n is zero or less. */
/* likely: EVP_DecodeBlock (high; SSLeay's encode.c function with the same character table) */
// src: PES6 src/overlays/https/func_00BB3090.c func_00BB3090
int func_006E3558(unsigned char *t, unsigned char *f, int n) {
    int i;
    int ret = 0;
    int a;
    int b;
    int c;
    int d;
    unsigned long l;
    while ((D_00756058[(*f) & 0x7f] == 0xE0) && (n > 0)) {
        f++;
        n--;
    }

    while ((n > 3) && ((D_00756058[f[n - 1] & 0x7f] | 0x13) == 0xF3)) {
        n--;
    }

    if ((n % 4) != 0) {
        return -1;
    }
    for (i = 0; i < n; i += 4) {
        a = D_00756058[(*(f++)) & 0x7f];
        b = D_00756058[(*(f++)) & 0x7f];
        c = D_00756058[(*(f++)) & 0x7f];
        d = D_00756058[(*(f++)) & 0x7f];
        if ((((a & 0x80) || (b & 0x80)) || (c & 0x80)) || (d & 0x80)) {
            return -1;
        }
        l = (((((unsigned long)a) << 18L) | (((unsigned long)b) << 12L)) | (((unsigned long)c) << 6L)) |
            ((unsigned long)d);
        *(t++) = ((unsigned char)(l >> 16L)) & 0xff;
        *(t++) = ((unsigned char)(l >> 8L)) & 0xff;
        *(t++) = ((unsigned char)l) & 0xff;
        ret += 3;
    }

    return ret;
}
