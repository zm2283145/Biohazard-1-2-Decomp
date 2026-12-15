// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BE1B78.c */
/* netdnas: frees one entry of a certificate revocation list: serial number, date and extensions. SSL-C 2.1.0, the
   overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1B78.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0A40 func_006E0178
#define D_00710FA8 func_007006E0
#define func_00709C28 func_006F9360
#define func_006D0028 func_006BF760
#endif

#include "ssl/netdnas_sslc.h"

extern void D_00710FA8(X509_EXTENSION *a); /* likely X509_EXTENSION_free */

/* likely: X509_REVOKED_free (high; SSLeay's x_crl.c function over X509_REVOKED) */
// src: PES6 src/overlays/https/func_00BE1B78.c func_00BE1B78
void func_00710A30(X509_REVOKED *a) {
    if (a == 0) {
        return;
    }
    func_006D0028(a->serialNumber);
    func_006D0028(a->revocationDate);
    func_00709C28(a->extensions, D_00710FA8);
    func_006F0A40(a);
}
