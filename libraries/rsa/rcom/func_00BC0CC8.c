// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0CC8.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_mtime_import: reads a time from an external format; 0x2721 without an output. */

/* the shared headers below still use these donor placeholders */
#define func_00BDBF58 time_mi_import
#include "http/platform_time.h"

// src: PES6 src/overlays/https/func_00BC0CC8.c func_00BC0CC8
s32 R_mtime_import(const void *data, s32 length, s32 format, HttpsTime *out) {
    HttpsPlatformTime value;
    s32 status;

    if (!out) {
        return 0x2721;
    }
    status = time_mi_import(&value, format, data, length);
    *out = value.time;
    return status;
}
