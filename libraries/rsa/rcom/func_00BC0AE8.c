// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0AE8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_mtime: the current time. */

/* the shared headers below still use these donor placeholders */
#define func_00BDCAE8 time_mi_time
#include "http/platform_time.h"

// src: PES6 src/overlays/https/func_00BC0AE8.c func_00BC0AE8
HttpsTime *R_mtime(HttpsTime *out) {
    HttpsPlatformTime now;

    if (out) {
        if (time_mi_time(&now) == 0) {
            *out = now.time;
            return out;
        }
    }
    return 0;
}
