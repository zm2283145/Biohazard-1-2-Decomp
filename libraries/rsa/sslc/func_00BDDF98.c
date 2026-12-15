// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDDF98.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_cmp_current_time.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDF98.c. */

#include "http/m2c.h"

/* an ASN.1 string, as far as this reaches it */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 type;
    /* 0x08 */ s32 data;
} Asn1Str;

M2C_UNK R_time(s32);

extern s32 R_time_new(void);

M2C_UNK R_time_free(s32);

s32 R_time_cmp(s32, s32);

M2C_UNK R_time_import(s32, s32, M2C_UNK, s32);

// src: PES6 src/overlays/https/func_00BDDF98.c func_00BDDF98
s32 X509_cmp_current_time(void *asn1Time) {
    s32 result;
    s32 when;
    s32 now;

    now = R_time_new();
    when = R_time_new();
    R_time(now);
    if (((Asn1Str *)asn1Time)->type == 0x17) {
        R_time_import(((Asn1Str *)asn1Time)->data, ((Asn1Str *)asn1Time)->length, 1, when);
    }
    result = R_time_cmp(when, now);
    R_time_free(when);
    R_time_free(now);
    return result;
}
