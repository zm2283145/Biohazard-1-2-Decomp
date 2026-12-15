// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BE3280.c */
/* netdnas: drops one reference to an X.509 certificate and frees it with its parts when none is left. The source path
   is ./crypto/asn1/x_x509.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE3280.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006D0028 func_006BF760
#define func_006F0730 func_006DFE68
#define func_006F0A40 func_006E0178
#define func_0070F138 func_006FE870
#define func_0070FA88 func_006FF1C0
#define D_007798C0 f2_D_0074FBC0
#endif

#include "ssl/netdnas_sslc.h"

extern void func_0070F138(void *algorithm); /* likely X509_ALGOR_free */
extern void func_0070FA88(void *info);      /* likely X509_CINF_free */
extern char D_007798C0[];              /* "./crypto/asn1/../../crypto/asn1/x_x509.c" */

/* likely: X509_free (high; x_x509.c line 0x6B under the X.509 lock, freeing the same four parts as ref/sslc-2.1.0) */
// src: PES6 src/overlays/https/func_00BE3280.c func_00BE3280
void func_00712138(X509 *x) {
    if (x != NULL) {
        if (func_006F0730(&x->references, -1, 3, D_007798C0, 0x6B) <= 0) {
            func_0070FA88(x->unk04);
            func_0070F138(x->unk08);
            func_006D0028(x->unk0C);
            if (x->unk18 != NULL) {
                func_006F0A40(x->unk18);
            }
            func_006F0A40(x);
        }
    }
}
