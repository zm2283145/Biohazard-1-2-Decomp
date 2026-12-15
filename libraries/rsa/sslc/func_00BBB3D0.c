// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBB3D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   load_iv: reads num bytes of hex from a PEM header into an IV, advancing past them.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBB3D0.c. */

#include "nethttp/sslc/err.h"

// src: PES6 src/overlays/https/func_00BBB3D0.c func_00BBB3D0
int load_iv(unsigned char **fromp, unsigned char *to, int num) {
    int v;
    int i;
    unsigned char *from;
    from = *fromp;
    for (i = 0; i < num; i++) {
        to[i] = 0;
    }

    num *= 2;
    for (i = 0; i < num; i++) {
        if (((*from) >= '0') && ((*from) <= '9')) {
            v = (*from) - '0';
        } else if (((*from) >= 'A') && ((*from) <= 'F')) {
            v = ((*from) - 'A') + 10;
        } else if (((*from) >= 'a') && ((*from) <= 'f')) {
            v = ((*from) - 'a') + 10;
        } else {
            ERR_put_error(9, 101, 103, (void *)0, 0);
            return 0;
        }
        from++;
        to[i / 2] |= v << ((long)((!(i & 1)) * 4));
    }

    *fromp = from;
    return 1;
}
