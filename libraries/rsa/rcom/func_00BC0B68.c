// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0B68.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_mtime_offset: a time moved by a number of seconds and nanoseconds. */

/* the shared headers below still use these donor placeholders */
#define func_001C48E8 memset
#define func_00BDC838 time_mi_loffset
#include "http/platform_time.h"

// src: PES6 src/overlays/https/func_00BC0B68.c func_00BC0B68
HttpsTime *R_mtime_offset(HttpsTime *out, const HttpsTime *from, s64 seconds, s32 nanoseconds) {
    HttpsPlatformTime value;

    memset(&value, 0, sizeof(value));
    if (out) {
        if (from) {
            value.time = *from;
        }
        if (time_mi_loffset(&value, &value, nanoseconds, seconds) == 0) {
            *out = value.time;
            return out;
        }
    }
    return 0;
}
