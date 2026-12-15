// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDEC70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_set_critical: sets an extension's critical flag.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEC70.c. */

#include "http/ssleay_091b_types.h"

// src: PES6 src/overlays/https/func_00BDEC70.c func_00BDEC70
int X509_EXTENSION_set_critical(X509_EXTENSION *ex, int crit) {
    if (ex == 0) {
        return 0;
    }
    ex->critical = (crit) ? (0xFF) : (0);
    return 1;
}
