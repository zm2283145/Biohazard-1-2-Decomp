// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAC630.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_NAME_get_entry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC630.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720498[];

/* X509_NAME_get_entry, provider slot 25. */
// src: PES6 src/overlays/https/func_00BAC630.c func_00BAC630
X509_NAME_ENTRY *SSLCERT_NAME_get_entry(X509_NAME *name, s32 index) {
    typedef X509_NAME_ENTRY *(*Operation)(X509_NAME *name, s32 index);
    Operation operation = (Operation)D_00720498[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7e);
        return 0;
    }
    return operation(name, index);
}
